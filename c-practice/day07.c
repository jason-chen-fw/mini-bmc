#include <stdio.h>

struct sensor {
    const char *name;
    int temp;
    struct sensor *next;
};

int main(void) {
    struct sensor inlet = {"Inlet", 25, NULL};
    struct sensor dimm  = {"DIMM",  42, &inlet};
    struct sensor cpu   = {"CPU",   68, &dimm};
    struct sensor fan   = {"FAN",    35, &cpu};
    struct sensor *p = &fan;       // p 站在第一節
    while (p != NULL) {            // 還沒走到底
        printf("%s: %d C\n", p->name, p->temp);
        p = p->next;               // 走到下一節
    }
    return 0;
}