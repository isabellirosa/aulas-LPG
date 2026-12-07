#include <stdio.h>

void max_vetor(float vet[], int tam, float *pMax, int *pIndice){
    int maximo = vet[0];
    int indice = 0;
    for (int i = 0; i < tam; i++)
    {
        if(vet[i]>maximo){
            maximo = vet[i];
            indice = i;
        }
    }
    *pMax = maximo;
    *pIndice = indice;
}

int main(){
    int n, indice;
    float max;
    printf("digite o tamanho do vetor:");
    scanf("%d", &n);

    float v[n];
    for (int i = 0; i < n; i++)
    {
        printf("digite o valor %d do vetor: ", i+1);
        scanf("%f", &v[i]);
    }
    max_vetor(v, n, &max, &indice);
    printf("\nO maximo é %.2f e o seu indice é %d\n", max, indice);
}
