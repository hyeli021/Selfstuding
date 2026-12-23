// 목표: 원형 경로에서 시계 방향과 반시계 방향 중 더 짧은 회전을 고른다.
// 입력: 현재 각도와 목표 각도(각각 0~359). 출력: 시계 방향은 양수, 반대는 음수.
// 180도로 같으면 시계 방향을 택한다. 350 10을 입력하면 20이 출력된다.
#include <stdio.h>

int main(void) {
    int from, to;
    if (scanf("%d%d", &from, &to) != 2 ||
        from < 0 || from > 359 || to < 0 || to > 359) {
        return 1;
    }
    // 360을 더해 음수 나머지를 피한다. 두 후보의 절댓값 합은 한 바퀴다.
    int clockwise = (to - from + 360) % 360;
    int shortest = clockwise <= 180 ? clockwise : clockwise - 360;
    printf("%d\n", shortest);
    return 0;
}
