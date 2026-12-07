#include <stdio.h>

void inc_dec (int *a, int *b){
(*a) ++;
(*b) --;
}
int main()
{
 int x,y;
 scanf("%d", &x);
 scanf("%d", &y);
 int *px = &x;
 int *py = &y;
 inc_dec(px, py);
 printf("x: %d, y: %d", x,y);
}