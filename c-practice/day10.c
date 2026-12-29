#include <string.h>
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
struct sensor *remove_sensor(struct sensor *head, const char *name) {
    struct sensor *prev = NULL;
    struct sensor *p = head;

    while (p != NULL && strcmp(p->name, name) != 0) {
        prev = p;              // prev 先跟上
        p = p->next;           // p 再往前
    }

    if (p == NULL) {           // 走完都沒找到
        return head;
    }
    if (prev == NULL) {        // 要刪的是第一節
        head = p->next;
    } else {                   // 中間或最後
        prev->next = p->next;
    }
    free(p);
    return head;
}
struct sensor *reverse_list(struct sensor *head) {
    struct sensor *prev = NULL;
    struct sensor *p    = head;

    while(p!=NULL){
        struct sensor *next = p->next;
        p->next = prev;
        prev = p;
        p = next;         
    }
    return prev;                     // 新的第一節
}
int main(void) {
    struct sensor *head = NULL;      // 一開始是空的

    head = add_front(head, "Inlet", 25);
    head = add_front(head, "DIMM", 42);
    head = add_front(head, "CPU", 68);

    //head = remove_sensor(head, "DIMM");
    head = reverse_list(head);
    struct sensor *p = head;
    while (p != NULL) {
        printf("%s: %d C\n", p->name, p->temp);
        p = p->next;
    }
    free_all(head);
    head = NULL;
    return 0;
}
