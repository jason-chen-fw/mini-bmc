#include<stdio.h>
#include<string.h>

int main(){
	char s[] = "hello";

	printf("strlen = %zu\n", strlen(s));
	printf("sizeof = %zu\n", sizeof(s));

	for(int i=0;i<6;i++){
		printf("s[%d] = %c (%d)\n",i, s[i], s[i]);

	}
	return 0;
}
