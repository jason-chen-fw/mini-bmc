#include <stdio.h>
#include <string.h>
// 第 1 題：交換兩個整數
void swap(int *a, int *b) {
    // 在這裡寫
	int c;
	c = *a;
	*a = *b;
	*b = c;

}

// 第 2 題：回傳 n 的二進位裡有幾個 1
// 例如 13 = 1101，要回傳 3
int count_bits(unsigned int n) {
    // 在這裡寫
    int a = 0;
    while(n>0){
	if(n%2 == 1){
	    a+=1;
	}
    n/=2;
    }
    return a;
}

// 第 3 題：原地反轉字串
// 例如 "hello" 變成 "olleh"
void reverse(char *s) {
    // 在這裡寫
    int left = 0;
    int right = strlen(s)-1;
    while(left < right){
        char tmp = s[left];
	s[left] = s[right];
	s[right] = tmp;
	left ++;
	right --;
    }
}

int main(void) {
    int x = 1, y = 2;
    swap(&x, &y);
    printf("Q1: x=%d y=%d (expect x=2 y=1)\n", x, y);

    printf("Q2: %d (expect 3)\n", count_bits(13));

    char s[] = "hello";
    reverse(s);
    printf("Q3: %s (expect olleh)\n", s);

    return 0;
}


