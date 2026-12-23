// 목표: 음수 나머지를 보정해 회전 후 방향을 0~359도로 나타낸다.
// 입력은 처음 방향(0~359)과 시계 방향 회전량(-3600~3600)이다.
// 예: 10 -30을 입력하면 반시계 방향으로 30도 회전한 340이 출력된다.
#include <stdio.h>

int main(void) {
    int heading, turn;
    if (scanf("%d%d", &heading, &turn) != 2 ||
        heading < 0 || heading >= 360 || turn < -3600 || turn > 3600) {
        return 1;
    }

    int angle = (heading + turn) % 360;
    if (angle < 0) {
        angle += 360;  // C에서는 -20 % 360의 결과가 -20이다.
    }
    printf("%d\n", angle);
    return 0;
}
