void mostra_vetores( int n_listas, int *p_qndValores, int **p_listas){
    for(int i=0 ; i < n_listas; i++){
        printf("Valores na linha %d", i+1);
        for (int j = 0; i < p_qndValores[i]; j++)
        {
            printf(" %d ", p_listas[i][j]);
        }
    }
}