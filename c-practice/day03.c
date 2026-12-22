#include <stdio.h>

int main(){

	int arr[4] = {10, 20, 30, 40};
	int *p = arr;
	
	for (int i = 0; i < 4; i++){
		printf("p+%d=%p, value = %d\n",i, (void *)(p+i), *(p+i));
	}
	return 0;

}
