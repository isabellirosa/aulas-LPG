#include <stdio.h>

void cacula_hora(int totalMinutos, int *ph, int *pm){
int horas = totalMinutos/60;
*pm = totalMinutos - (horas*60);
while(horas >= 24){
    horas = horas - 24;
}
*ph = horas;
}

int main(){
    int minutosTotais, minutos, horas;
    printf("Digite quantos minutos se passaram durante o dia:");
    scanf("%d", &minutosTotais);
    cacula_hora(minutosTotais, &horas, &minutos);
    printf("Horario: %d horas e %d minutos\n", horas, minutos);
}