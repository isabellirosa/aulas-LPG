#include <stdio.h>
#include <stdlib.h>

int *busca(int v[], int n, int chave)
{
    int *v_resultante = malloc(sizeof(int));
    int qnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (v[i] == chave)
        {
            v_resultante = realloc(v_resultante, (qnt + 2) * sizeof(int));
            v_resultante[qnt] = i;
            qnt++;
        }
    }
    v_resultante[qnt] = -1;
    return v_resultante;
}

int main()
{
    int n;
    printf("Digite quantos valores deseja:");
    scanf("%d", &n);
    int *v = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        scanf("%d", (v + i));
    }
    int chave;
    printf("Digite a chave:");
    scanf("%d", &chave);
    int *vetor_resultante = busca(v, n, chave);
    for (int i = 0; i <= n; i++)
    {
        if (vetor_resultante[i] == -1)
        {
            break;
        }
        else
        {
            printf("%d\n", vetor_resultante[i]);
        }
    }
    // int v={3,6,7,-1,3,12,9,8,3,17};
    // int chave = 3;
}