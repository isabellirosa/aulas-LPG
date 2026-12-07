#include <stdio.h>
#include <stdlib.h>

int main(){
    int *p = malloc( sizeof(int) * 4);
    int *vp[4]; // vetor de ponteiros
    for (int i = 0; i < 4; i++)
    {
        vp[i] = malloc( sizeof(int) * 3); // basicamente um vetor de ponteiros e os ponteiros sao vetores, logo teremos algo como uma matriz
    }
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; i < 3; i++)
        {
            scanf("%d",  vp[i][j]);
        }
        
    }
    
}