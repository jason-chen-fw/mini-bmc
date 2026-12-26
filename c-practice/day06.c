#include <stdio.h>

struct sensor {
	int id;
	int addr;
	float temp;
};

void warm_up(struct sensor *s){
	s->temp = s->temp + 1.0f;
}

struct A {
    char a;
    int  b;
    char c;
};

struct B {
    int  b;
    char a;
    char c;
};

int main(void){
	struct sensor s1 = {1, 0x18, 25.5f};

	printf("id=%d addr=0x%x temp=%.1f\n", s1.id, s1.addr, s1.temp);

	warm_up(&s1);
	printf("after: %.1f\n", s1.temp);

	printf("size = %zu\n", sizeof(struct sensor));
	printf("A = %zu, B = %zu\n", sizeof(struct A), sizeof(struct B));
	return 0;
}


