#include <stdio.h>

int main(){

	unsigned int x = 5;

	x = x | (1u << 3);
	printf("set 3: %u\n", x);

	x = x & ~(1u << 2);
	printf("clear 2: %u\n", x);

	printf("bit 3 = %u\n", (x >> 3) & 1u);
    	printf("bit 2 = %u\n", (x >> 2) & 1u);

	x = x ^ (1u << 0);
    	printf("toggle 0: %u\n", x);

	x = x ^ (1u << 0);
	printf("toggle 0: %u\n", x);
    	return 0;
}
