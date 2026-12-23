/*
 * 목표: 비트 AND(&)로 한 숫자에서 세 버튼의 상태를 따로 읽는다.
 * 왼쪽은 4(100), 가운데는 2(010), 오른쪽은 1(001)을 담당한다.
 * 입력: ButtonMask에서 출력한 정수 하나(0~7).
 * 출력: 왼쪽, 가운데, 오른쪽 순서로 눌림은 1, 떼면 0.
 * 예: 5를 입력하면 1 0 1이 나온다. 5 = 4 + 1이기 때문이다.
 */
#include <stdio.h>

int main(void) {
    int mask;
    if (scanf("%d", &mask) != 1 || mask < 0 || mask > 7) {
        fprintf(stderr, "0~7 사이의 정수를 입력하세요.\n");
        return 1;
    }

    // AND의 결과는 4나 2도 될 수 있으므로 0과 비교해 0 또는 1로 바꾼다.
    int left = (mask & 4) != 0;
    int middle = (mask & 2) != 0;
    int right = (mask & 1) != 0;
    printf("%d %d %d\n", left, middle, right);
    return 0;
}
