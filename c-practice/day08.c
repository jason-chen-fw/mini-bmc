#include <stdio.h>
#include <stdlib.h>

struct sensor {
    const char *name;
    int temp;
    struct sensor *next;
};

struct sensor *add_front(struct sensor *head, const char *name, int temp) {
    struct sensor *s = malloc(sizeof(struct sensor));
    if (s == NULL) {
        return head;          // 租不到，原本的串列不變
    }
    s->name = name;
    s->temp = temp;
    s->next = head;           // ① 新的接到原本第一節
    return s;                 // ② 新的變成第一節
}
void free_all(struct sensor *head){
    struct sensor *p = head;
    while (p != NULL){
        struct sensor *next = p->next;
        free(p);
        p = next;
    }
}

int main(void) {
    struct sensor *head = NULL;      // 一開始是空的

    head = add_front(head, "Inlet", 25);
    head = add_front(head, "DIMM", 42);
    head = add_front(head, "CPU", 68);

    struct sensor *p = head;
    while (p != NULL) {
        printf("%s: %d C\n", p->name, p->temp);
        p = p->next;
    }
    free_all(head);
    head = NULL;
    return 0;
}
