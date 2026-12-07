#include <stdio.h>

void min_matriz(float mat[3][4], float *pMin, int *pI, int *pJ){
*pMin = mat[0][0];
*pI = 0;
*pJ = 0;
for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if(mat[i][j]<*pMin){
                *pMin = mat[i][j];
                *pI = i;
                *pJ = j;
            }
        }
    }
}

int main(){
    float matriz[3][4];
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            printf("Digite o elemento da linha %d da coluna %d", i,j);
            scanf("%f", &matriz[i][j]);
        }
    }
    float min;
    int i, j;

    min_matriz(matriz, &min, &i ,&j);

    printf("O menor valor é: %f seus indices sao %d e %d \n", min, i, j);   
}
