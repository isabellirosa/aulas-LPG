#include <stdio.h>

void troca_valor(float *x, float *y){
float aux = *x;
*x = *y;
*y = aux;
}

int main(){

float x, y;
scanf("%f %f", &x, &y);

printf("Valor x: %.2f  Valor y: %.2f \n", x,y);

troca_valor(&x, &y);

printf("Valores trocados x: %.2f   y: %.2f \n", x,y);

}