#include <stdio.h>

void print_warning(int temp) {
    printf("警告：%d 度\n", temp);
}
void fan_full_speed(int temp) {
    printf("風扇全速：%d 度\n", temp);
}

void check_temp(int temp, void (*callback)(int)) {
    if (temp > 80) {
        callback(temp);
    }
}

int main(void) {
    check_temp(68, print_warning);
    check_temp(95, print_warning);
    check_temp(95, fan_full_speed);
    return 0;
}

