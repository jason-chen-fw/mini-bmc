#include <stdio.h>

struct sensor {
    const char *name;
    int (*read)(int id);
};

int read_cpu(int id) {
    printf("  (I2C, id=%d) ", id);
    return 68;
}

int read_fan(int id) {
    printf("  (PWM/Tach, id=%d) ", id);
    return 3000;
}

int read_volt (int id){
    printf(" (ADC, id=%d) ", id);
    return 12;
}

int main(void) {
    struct sensor list[3] = {
        {"CPU", read_cpu},
        {"FAN", read_fan},
        {"P12V", read_volt},
    };

    for (int i = 0; i < 3; i++) {
        int value = list[i].read(i);
        printf("%s = %d\n", list[i].name, value);
    }
    return 0;
}
