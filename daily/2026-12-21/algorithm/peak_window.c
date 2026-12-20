/*
 * 학습 목표
 *   연속된 K개의 센서값 합이 최대인 구간을 슬라이딩 윈도우로 찾는다.
 *   구간의 길이가 같으면 합이 가장 큰 구간의 평균도 가장 크다.
 *
 * 입력은 N과 K(1 <= K <= N <= 10000), 이어서 센서값 N개(0~1023)이다.
 * 출력은 1부터 세는 시작 위치와 최대 합이다. 동점이면 가장 앞 구간을 고른다.
 *
 * 입력 예시
 * 7 3
 * 200 100 400 300 600 100 100
 * 출력 예시
 * 3 1300
 * 세 번째부터 다섯 번째까지 400 + 300 + 600 = 1300이다.
 */
#include <stdio.h>

enum { MAX_N = 10000 };

int main(void) {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2 || n < 1 || n > MAX_N || k < 1 || k > n) {
        fprintf(stderr, "1 <= K <= N <= 10000 범위로 입력하세요.\n");
        return 1;
    }

    int readings[MAX_N];
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &readings[i]) != 1 || readings[i] < 0 || readings[i] > 1023) {
            fprintf(stderr, "%d번째 센서값을 확인하세요.\n", i + 1);
            return 1;
        }
    }

    long sum = 0;
    for (int i = 0; i < k; ++i) {
        sum += readings[i];
    }
    long best_sum = sum;
    int best_start = 0;

    // 한 칸씩 옮길 때 나가는 값과 들어오는 값만 처리하므로 시간 복잡도는 O(N)이다.
    for (int right = k; right < n; ++right) {
        sum -= readings[right - k];
        sum += readings[right];
        if (sum > best_sum) {  // 같은 합이면 먼저 찾은 위치를 유지한다.
            best_sum = sum;
            best_start = right - k + 1;
        }
    }

    printf("%d %ld\n", best_start + 1, best_sum);
    return 0;
}
