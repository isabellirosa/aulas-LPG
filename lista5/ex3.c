#include <stdio.h>

#define PI 3.14159265358979323846

void calcula_circulo(float raio, float *pPerimetro, float *pArea){
*pPerimetro = 2*PI*raio;
*pArea = PI*(raio*raio);
}

int main(){

float r, perimetro, area;
scanf("%f", &r);

calcula_circulo(r, &perimetro, &area);

printf("Perimetro: %.2f \nArea: %.2f\n", perimetro, area);

}