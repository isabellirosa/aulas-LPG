#include <stdio.h>

void max_min(int vet[], int tam, int *pMin, int *pMax){
int menor = vet[0];
int maior = vet[0];
for (int i = 0; i < tam; i++)
{
    if(vet[i]<menor){
        menor = vet[i];
    }
    if(vet[i]>maior){
        maior = vet[i];
    }
*pMin = menor;
*pMax = maior;
}

}

int main(){
    int n, min, max;
    printf("digite o tamanho do vetor:");
    scanf("%d", &n);

    int v[n];
    for (int i = 0; i < n; i++)
    {
        printf("digite o valor %d do vetor: ", i+1);
        scanf("%d", &v[i]);
    }
    max_min(v, n, &min, &max);
    printf("\nO minimo é %d e o maximo é %d\n", min, max);
}
