"""Build one day's standalone practice files. No model API or external credentials."""
from datetime import date, datetime
from pathlib import Path
from tempfile import TemporaryDirectory
from zoneinfo import ZoneInfo
import itertools
import os
import random
import subprocess as sp
import sys

START = date(2026, 12, 24)
ROOT = Path("daily")
COURSE = 12


def run(*args, **kw):
    return sp.run(args, check=True, **kw)


# Each row pairs C source with a Python reference calculation for the tests.
conversions = [
    ("5V 기준으로 전압을 mV로 반올림", "(v * 5000 + 511) / 1023", lambda x: round(x * 5000 / 1023)),
    ("8비트 밝기 반전", "255 - v / 4", lambda x: 255 - x // 4),
    ("중앙값 512와의 거리", "v < 512 ? 512 - v : v - 512", lambda x: abs(x - 512)),
    ("16단계로 양자화", "v >> 6", lambda x: x // 64),
    ("하위 5비트 추출", "v & 31", lambda x: x % 32),
    ("유효 구간으로 제한", "v < 100 ? 100 : (v > 900 ? 900 : v)", lambda x: min(900, max(100, x))),
    ("각도를 0~180도로 환산", "v * 180 / 1023", lambda x: int(x * 180 / 1023)),
    ("기준점에서 부호 있는 편차", "v - 512", lambda x: x - 512),
    ("상위 비트와 하위 비트 교환", "(v >> 5) | ((v & 31) << 5)", lambda x: x % 32 * 32 + x // 32),
    ("10% 간격으로 반올림한 백분율", "((v * 10 + 511) / 1023) * 10", lambda x: round(x * 10 / 1023) * 10),
    ("작은 잡음 제거", "v < 50 ? 0 : v", lambda x: x if x >= 50 else 0),
    ("제곱 비례 밝기", "v * v / 1023", lambda x: x*x//1023),
]

stats = [
    ("평균 초과 횟수", "0", "if (x * n > total) ++result;", lambda a: sum(x*len(a)>sum(a) for x in a)),
    ("최댓값의 첫 순번", "1", "if (x > a[result - 1]) result = i + 1;", lambda a: a.index(max(a))+1),
    ("끝값과 같은 원소 개수", "0", "if (x == a[n - 1]) ++result;", lambda a: a.count(a[-1])),
    ("최솟값", "a[0]", "if (x < result) result = x;", min),
    ("연속한 두 값의 최대 차이", "0", "if (i > 0 && abs(x - a[i - 1]) > result) result = abs(x - a[i - 1]);", lambda a: max([0]+[abs(x-y) for x,y in zip(a,a[1:])])),
    ("첫 값 초과 횟수", "0", "if (x > a[0]) ++result;", lambda a: sum(x>a[0] for x in a)),
    ("홀수 순번의 합", "0", "if (i % 2 == 0) result += x;", lambda a: sum(a[::2])),
    ("상승한 횟수", "0", "if (i > 0 && x > a[i - 1]) ++result;", lambda a: sum(y>x for x,y in zip(a,a[1:]))),
    ("순번을 가중치로 준 합", "0", "result += (i + 1) * x;", lambda a: sum(i*x for i,x in enumerate(a,1))),
    ("절댓값 합", "0", "result += abs(x);", lambda a: sum(map(abs,a))),
    ("최솟값의 마지막 순번", "1", "if (x <= a[result - 1]) result = i + 1;", lambda a: len(a)-a[::-1].index(min(a))),
    ("교대 합", "0", "result += (i % 2 == 0) ? x : -x;", lambda a: sum(a[::2])-sum(a[1::2])),
]

rules = [
    ("600 이상", "x >= 600", lambda x: x>=600),
    ("홀수", "x % 2 == 1", lambda x: x%2==1),
    ("중앙 구간 400~623", "x >= 400 && x <= 623", lambda x: 400<=x<=623),
    ("하위 2비트가 모두 1", "(x & 3) == 3", lambda x: x%4==3),
    ("200 미만 또는 800 초과", "x < 200 || x > 800", lambda x: not 200<=x<=800),
    ("3의 배수", "x % 3 == 0", lambda x: x%3==0),
    ("포화값 0 또는 1023", "x == 0 || x == 1023", lambda x: x in (0,1023)),
    ("십의 자리가 5 이상", "x / 10 % 10 >= 5", lambda x: x//10%10>=5),
    ("비트 5가 켜짐", "(x & 32) != 0", lambda x: x%64>=32),
    ("양의 두 자리 수", "x >= 10 && x < 100", lambda x: 10<=x<100),
    ("7로 나눈 나머지가 2 이하", "x % 7 <= 2", lambda x: x%7<=2),
    ("두 상위 비트가 서로 다름", "((x >> 8) & 1) != (x >> 9)", lambda x: 256<=x<768),
]


def groups(a, bit):
    return [len(list(g)) for k,g in itertools.groupby(a) if k == bit]


problems = [
    ("조건을 만족하는 연속 구간 수", "직전이 거짓인 시작점만 센다.", "if (x && (i == 0 || !a[i-1])) ++result;", lambda a: len(groups(a,1))),
    ("처음과 마지막 참 사이의 길이", "양 끝을 포함한다. 참이 없으면 0이다.", "if (x) {\n            if (first < 0) first = i;\n            result = i - first + 1;\n        }",lambda a: len(a)-a.index(1)-a[::-1].index(1) if any(a) else 0),
    ("상태가 바뀐 횟수", "바로 앞 상태와 다를 때만 센다.", "if (i > 0 && x != a[i-1]) ++result;", lambda a: len(groups(a,0))+len(groups(a,1))-1),
    ("참으로만 이뤄진 부분 배열 수", "현재까지 연속된 참의 수만큼 새 구간이 생긴다.", "streak = x ? streak + 1 : 0;\n        result += streak;",lambda a: sum(k*(k+1)//2 for k in groups(a,1))),
    ("마지막 참의 순번", "왼쪽부터 순번을 덮어쓴다. 없으면 0이다.", "if (x) result = i + 1;",lambda a: len(a)-a[::-1].index(1) if any(a) else 0),
    ("연속해서 세 번 참이 된 첫 끝 순번", "거짓에서 길이를 초기화하고 3이 되면 멈춘다. 없으면 0이다.", "streak = x ? streak + 1 : 0;\n        if (streak == 3) {\n            result = i + 1;\n            break;\n        }",lambda a: next((i+3 for i in range(len(a)-2) if all(a[i:i+3])),0)),
    ("조건을 만족하는 서로 다른 두 위치의 쌍 수", "새 참은 앞서 만난 모든 참과 한 쌍씩 맺는다.", "if (x) {\n            result += seen;\n            ++seen;\n        }", lambda a: sum(a)*(sum(a)-1)//2),
    ("양옆이 거짓인 고립된 참 개수", "배열 양 끝은 이웃이 둘이 아니므로 제외한다.", "if (i > 0 && i+1 < n && x && !a[i-1] && !a[i+1]) ++result;",lambda a: sum(not l and m and not r for l,m,r in zip(a,a[1:],a[2:]))),
    ("가장 긴 교대 구간 길이", "이웃한 상태가 같으면 현재 길이를 1로 되돌린다.", "streak = (i > 0 && x != a[i-1]) ? streak + 1 : 1;\n        if (streak > result) result = streak;",lambda a: max(groups([v^(i%2) for i,v in enumerate(a)],0)+groups([v^(i%2) for i,v in enumerate(a)],1))),
    ("참과 거짓의 개수가 같아지는 가장 긴 접두 구간 길이", "첫 값부터 참은 +1, 거짓은 -1로 더해 0인 위치를 기록한다.", "balance += x ? 1 : -1;\n        if (balance == 0) result = i + 1;",lambda a: max([0]+[i for i in range(1,len(a)+1) if sum(a[:i])*2==i])),
    ("가장 가까운 두 참의 순번 차이", "직전 참과의 거리만 비교한다. 쌍이 없으면 0이다.", "if (x) {\n            if (last >= 0 && (!result || i-last < result)) result = i-last;\n            last = i;\n        }",lambda a: min((j-i for i in range(len(a)) for j in range(i+1,len(a)) if a[i] and a[j]),default=0)),
    ("연속한 참을 겹치지 않게 두 개씩 묶은 쌍 수", "두 개를 묶거나 거짓이 나오면 대기 상태를 지운다.", "if (x && pending) ++result;\n        pending = x && !pending;", lambda a: sum(k//2 for k in groups(a,1))),
]

# Revisit a pair of topics with a different time lag after 144 lessons.
def select(day, shift):
    block, step = divmod(day, COURSE)
    return step, (step * 5 + block + shift) % COURSE, block // COURSE


def lesson(day, algorithm):
    i, j, lag = select(day, 3 if algorithm else 0)
    if algorithm:
        name, expr, convert = rules[i]
        task, hint, body, answer = problems[j]
        title = task + " 구하기 (참 조건은 " + name + ")"
        init = "0"
    else:
        name, expr, convert = conversions[i]
        task, init, body, answer = stats[j]
        title = name + " 후 " + task + " 구하기"
        hint = "변환 함수와 배열 순회를 분리한다. 배열 인덱스는 0부터 시작한다."
    extra = ""
    for var in ("first", "streak", "seen", "balance", "last", "pending"):
        if var in body:
            extra += "    int " + var + (" = -1;\n" if var in ("first","last") else " = 0;\n")
    if "total" in body:
        extra += "    int total = 0;\n    for (int k = 0; k < n; ++k) total += a[k];\n"
        hint = "평균을 정수로 나누면 소수점이 사라진다. 값에 개수를 곱해 합계와 비교한다."
    if lag:
        title = f"{lag}칸 차분에서 " + title
        hint = f"각 값과 {lag}칸 전 값의 차이에 절댓값을 취한다. 앞쪽의 부족한 값은 0으로 둔다. " + hint
        extra_input = f"        raw[i] = v;\n        v = abs(v - (i >= {lag} ? raw[i - {lag}] : 0));\n"
    else:
        extra_input = ""
    example = [0, 600, 711, 1023, 240, 511, 55, 830, 781, 605, 128, 32]
    def oracle(seq):
        if lag:
            seq = [abs(x-y) for x,y in zip(seq, [0]*lag+seq)]
        return answer([int(convert(x)) for x in seq])
    expr = expr.replace("x", "v") if algorithm else expr
    raw = "    int raw[100];\n" if lag else ""
    source = f"""// 목표: {title}
// 원리: {hint}
// 입력은 개수 N(1~100)과 0~1023의 정수 N개다. 순번은 1부터 센다.
// 입력 예시: {len(example)} {' '.join(map(str,example))}
// 출력 예시: {oracle(example)}
#include <stdio.h>
#include <stdlib.h>

static int transform(int v) {{
    return {expr};
}}

int main(void) {{
    int n, a[100];
{raw}    if (scanf("%d", &n) != 1 || n < 1 || n > 100) return 1;
    for (int i = 0; i < n; ++i) {{
        int v;
        if (scanf("%d", &v) != 1 || v < 0 || v > 1023) return 1;
{extra_input}        a[i] = transform(v);
    }}

    int result = {init};
{extra}    for (int i = 0; i < n; ++i) {{
        int x = a[i];
        {body}
    }}
    printf("%d\\n", result);
    return 0;
}}
"""
    return title, source, example, oracle


def test_c(path, example, oracle, day):
    with TemporaryDirectory() as tmp:
        exe = Path(tmp) / "check"
        run("cc", "-std=c17", "-Wall", "-Wextra", "-Wpedantic", "-Wconversion",
            "-Werror", path, "-o", exe)
        rng = random.Random(day)
        cases = [example, [0], [1023], [0]*100, [1023]*100, [511,512]*50]
        cases += [[rng.randrange(1024) for _ in range(rng.randint(1,100))] for _ in range(40)]
        for seq in cases:
            data = str(len(seq))+" "+" ".join(map(str,seq))
            actual = run(exe, input=data, text=True, capture_output=True, timeout=3)
            if actual.stdout != str(oracle(seq))+"\n":
                raise ValueError((path, data, actual.stdout, oracle(seq)))
        for bad in ["0", "101", "1 -1", "1 1024", "2 10", "x"]:
            if sp.run([exe], input=bad, text=True, timeout=3).returncode != 1:
                raise ValueError(bad)
    return "경고 없이 컴파일, 예시·경계·무작위·오류 입력 52건 통과"


def sketch(day):
    i,j,lag = select(day, 6)
    condition, expr, _ = rules[i]
    actions = [
        ("조건이 참일 때 내장 LED 켜기", "", "digitalWrite(LED_BUILTIN, active ? HIGH : LOW);"),
        ("거짓에서 참으로 바뀐 횟수 출력", "static unsigned long count = 0;",
         "if (active && !prev) ++count;\n  Serial.println(count);"),
        ("참인 동안 내장 LED 점멸", "static bool on = false;",
         "on = active && !on;\n  digitalWrite(LED_BUILTIN, on);"),
        ("연속으로 참인 측정 횟수 출력", "static unsigned long streak = 0;",
         "streak = active ? streak + 1 : 0;\n  Serial.println(streak);"),
        ("참으로 바뀔 때 내장 LED 반전", "static bool on = false;",
         "if (active && !prev) on = !on;\n  digitalWrite(LED_BUILTIN, on);"),
        ("상태가 바뀔 때만 새 상태 출력", "", 'if (active != prev) Serial.println(active ? "ON" : "OFF");'),
        ("세 번 연속 참이면 내장 LED 켜기", "static int hits = 0;",
         "if (!active) hits = 0;\n  else if (hits < 3) ++hits;\n  digitalWrite(LED_BUILTIN, hits == 3);"),
        ("참에서 거짓으로 바뀔 때 직전 측정값 출력", "static int last = 0;",
         "if (prev && !active) Serial.println(last);\n  last = x;"),
        ("참이 끝나도 두 주기 더 내장 LED 켜기", "static int left = 0;",
         "if (active) left = 3;\n  digitalWrite(LED_BUILTIN, left > 0);\n  if (left > 0) --left;"),
        ("10회마다 조건을 만족한 비율 출력", "static int n = 0, hits = 0;",
         "if (active) ++hits;\n  if (++n == 10) {\n    Serial.println(hits * 10);\n    n = hits = 0;\n  }"),
        ("직전과 현재 상태가 다를 때 한 주기 동안 내장 LED 켜기", "",
         "digitalWrite(LED_BUILTIN, prev != active);"),
        ("조건에 맞는 값 중 최고 기록 갱신 시 출력", "static int best = -1;",
         "if (active && x > best) {\n    best = x;\n    Serial.println(best);\n  }"),
    ]
    action, decl, body = actions[j]
    title = action+" (참 조건은 "+condition+")"
    if lag:
        title = f"{lag}칸 차분에서 " + title
    if "prev" in body:
        decl += "\n  static bool prev = false;"
        body += "\n  prev = active;"
    read = "int x = analogRead(A0);"
    if lag:
        read = f"""// 원형 배열로 {lag}회 전의 값과 현재 값의 차이를 구한다. 초기 기록은 0이다.
  static int history[{lag}] = {{}}, index = 0;
  int raw = analogRead(A0);
  int x = abs(raw - history[index]);
  history[index] = raw;
  index = (index + 1) % {lag};"""
    source = f"""// 목표와 예상 동작: {title}
// 배선: UNO R4 WiFi에서 가변저항 양 끝은 5V와 GND, 중앙은 A0에 연결한다.
// 100ms마다 10비트 입력을 읽고 조건을 판단한다. 초기 상태는 거짓이다.
// 시리얼 출력은 9600bps로 관찰한다. static 지역 변수는 다음 호출에도 값이 유지된다.
void setup() {{
  Serial.begin(9600);
  analogReadResolution(10);
  pinMode(LED_BUILTIN, OUTPUT);
}}

void loop() {{
  static unsigned long lastMs = 0;
  unsigned long now = millis();
  if (now - lastMs < 100) return;
  lastMs = now;

  {read}
  bool active = {expr};
  {decl.strip()}
  {body}
}}
"""
    return title, source.replace("  \n","\n")


def main():
    today = datetime.now(ZoneInfo("Asia/Seoul")).date()
    day = (today - START).days
    if not 0 <= day < 14400:
        raise ValueError(today)
    base = ROOT / today.isoformat()
    files = []
    for kind in ("c", "algorithm", "embedded"):
        folder = base / kind
        if folder.exists() and any(folder.iterdir()):
            print(f"{kind} 이미 등록됨")
            continue
        if kind == "embedded":
            title, src = sketch(day)
            path = folder / "SignalMonitor" / "SignalMonitor.ino"
        else:
            title, src, example, oracle = lesson(day, kind == "algorithm")
            path = folder / ("events.c" if kind == "algorithm" else "convert.c")
        if any(p.is_symlink() for p in path.parents):
            raise ValueError(path)
        path.parent.mkdir(parents=True, exist_ok=True)
        with path.open("x", encoding="utf-8") as out:
            out.write(src)
        if kind == "embedded":
            with TemporaryDirectory() as tmp:
                run("arduino-cli", "compile", "--fqbn", "arduino:renesas_uno:unor4wifi",
                    "--build-path", tmp, "--jobs", "4", path.parent)
            verdict = "UNO R4 WiFi 컴파일 통과, 실물 동작 미검증"
        else:
            verdict = test_c(path, example, oracle, day)
        files.append((path, title, verdict))
        print(path, title, verdict, flush=True)

    if sys.argv[1:] == ["--publish"] and files:
        if os.getenv("GITHUB_REPOSITORY") != "hyeli021/Selfstuding" or os.getenv("GITHUB_REPOSITORY_ID") != "1376934355" or os.getenv("GITHUB_REF") != "refs/heads/main":
            raise RuntimeError("저장소 또는 브랜치 불일치")
        if sp.check_output(["git","status","--porcelain","--untracked-files=no"]):
            raise RuntimeError("기존 파일 변경 감지")
        for path, title, verdict in files:
            run("git", "add", "--", path)
            run("git", "diff", "--cached", "--check")
            run("git", "commit", "-m", title, "--", path)
        run("git", "push", "origin", "HEAD:refs/heads/main")
        head = sp.check_output(["git","rev-parse","HEAD"],text=True).strip()
        remote = sp.check_output(["git","ls-remote","origin","refs/heads/main"],text=True).split()[0]
        if remote != head:
            raise RuntimeError("원격 main 확인 필요")
        with open(os.environ["GITHUB_STEP_SUMMARY"],"a") as f:
            for path,title,verdict in files:
                print(f"- [{title}](https://github.com/hyeli021/Selfstuding/blob/{head}/{path}) · {verdict}", file=f)


if __name__ == "__main__":
    main()
