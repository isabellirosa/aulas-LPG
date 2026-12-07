
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct data
{
    int dia;
    int mes;
    int ano;
};

struct pessoa
{
    char nome[30];
    char telefone[20];
    struct data nascimento;
};

void le_data(struct data *p)
{
    printf("Digite o dia: ");
    scanf("%d", &p->dia);

    printf("Digite o mes: ");
    scanf("%d", &p->mes);

    printf("Digite o ano: ");
    scanf("%d", &p->ano);
}

void mostra_data(struct data *x)
{
    printf("%02d/%02d/%04d\n", x->dia, x->mes, x->ano);
}

void le_pessoa(struct pessoa *p)
{
    printf("Digite o nome: ");
    fgets(p->nome, sizeof(p->nome), stdin);
    p->nome[strcspn(p->nome, "\n")] = '\0';

    printf("Digite o numero de telefone: ");
    fgets(p->telefone, sizeof(p->telefone), stdin);
    p->telefone[strcspn(p->telefone, "\n")] = '\0';

    printf("Digite a data de nascimento:\n");
    le_data(&p->nascimento);

    getchar();
}

void mostra_pessoa(struct pessoa *x)
{
    printf("\nNome: %s\n", x->nome);
    printf("Telefone: %s\n", x->telefone);
    printf("Data de nascimento: ");
    mostra_data(&x->nascimento);
}

void remover(struct pessoa *v, int indice, int *n)
{

    for (int i = indice; i < *n - 1; i++)
    {
        v[i] = v[i + 1];
    }

    (*n)--;
}

void ordena(struct pessoa **v, int *n)
{

    int quantidade = *n;

    struct pessoa *ordenado = malloc(quantidade * sizeof(struct pessoa));

    if (ordenado == NULL)
    {
        printf("erro ao alocar memoria\n");
        return;
    }

    for (int m = 0; m < quantidade; m++)
    {

        int indice_menor = 0;

        for (int i = 1; i < *n; i++)
        {

            if (strcmp((*v)[i].nome, (*v)[indice_menor].nome) < 0)
            {
                indice_menor = i;
            }
        }

        struct pessoa menor = (*v)[indice_menor];

        ordenado[m] = menor;

        remover(*v, indice_menor, n);
    }

    free(*v);

    *v = ordenado;

    *n = quantidade;
}

void busca_letra(struct pessoa *v, char letra, int n)
{
    printf("\nLista de pessoas que iniciam com a letra %d: \n", letra);
    int encontrou = 0;

    for (int i = 0; i < n; i++)
    {

        if (v[i].nome[0] == letra)
        {

            mostra_pessoa(&v[i]);
            encontrou = 1;
        }
    }

    if (encontrou == 0)
    {
        printf("Nenhuma pessoa encontrada!\n");
    }
}

void busca_ano(struct pessoa *v, int ano, int n)
{

    printf("\nLista de pessoas que nasceram a partir do ano %d: \n", ano);
    int encontrou = 0;

    for (int i = 0; i < n; i++)
    {
        if (v[i].nascimento.ano >= ano)
        {
            mostra_pessoa(&v[i]);
            encontrou = 1;
        }
    }
    if (encontrou == 0)
    {
        printf("Nenhuma pessoa encontrada!\n");
    }
}

int main()
{

    int n;

    printf("Digite quantas pessoas deseja: ");
    scanf("%d", &n);
    getchar();

    if (n <= 0)
    {
        printf("quantidade invalida\n");
        return 1;
    }

    struct pessoa *v = malloc(n * sizeof(struct pessoa));

    if (v == NULL)
    {
        printf("erro ao alocar memoria\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        printf("\nDigite as informacoes da pessoa %d\n", i + 1);
        le_pessoa(&v[i]);
    }

    ordena(&v, &n);

    printf("\npessoas ordenadas:\n");

    for (int i = 0; i < n; i++)
    {
        printf("\nInformacoes da pessoa %d\n", i + 1);
        mostra_pessoa(&v[i]);
    }

    printf("\nDigite uma letra para busca: \n");

    char letra;
    scanf("%c", &letra);
    busca_letra(v, letra, n);

    printf("\nDigite um ano para buscar pessoas que nasceram a partir dele: \n");

    int ano;
    scanf("%d", &ano);
    busca_ano(v, ano, n);

    free(v);

    return 0;
}
