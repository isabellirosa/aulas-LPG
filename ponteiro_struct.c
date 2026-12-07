#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Produto
{
    int codigo;
    char descricao[20];
    float preco;
};

void mostra_produto(struct Produto *x)
{
    printf("Codigo %d\n", x->codigo);
    printf("Descrição %s\n", x->descricao);
    printf("Preço: RS%.2f\n\n", x->preco);
}
void le_produto(struct Produto *p)
{
    printf("Codigo:\n");
    scanf("%d", &p->codigo);
    printf("Descricao:\n");
    scanf("%s", p->descricao);
    printf("Preço:\n");
    scanf("%f", &p->preco);
}
int busca(struct Produto *v, int n, int code)
{
    int encontrado = -1;
    for (int i = 0; i < n; i++)
    {
        if (v[i].codigo == code)
        {
            encontrado = i;
        };
    }
    if (encontrado >= 0)
    {
        printf("indice do produto correspondente ao codigo: %d\n", encontrado);
    }
    else
    {
        printf("Não foi encontrado um produto correspondente ao codigo\n");
    }
}

int main()
{
    // struct Produto k;

    // k.codigo = 123;
    // strcpy(k.descricao, "Cadero");
    // k.preco = 12.99;
    int n;
    printf("Digite quantos produtos deseja adicionar: ");
    scanf("%d", &n);

    struct Produto *v = (struct Produto *)(malloc(n * sizeof(struct Produto)));
    if (v == NULL)
        return 1;
    (v)->codigo = 123; // ambos fazem a mesma coisa :
    (*(v)).codigo = 123;

    for (int i = 0; i < n; i++)
    {
        printf("Digite as informaçoes do produto %d:\n", i + 1);
        le_produto(&v[i]);
    }
    for (int i = 0; i < n; i++)
    {
        mostra_produto(&v[i]);
    }

    int codigo;
    printf("Digite quantos um codigo de busca: ");
    scanf("%d", &codigo);

    busca(v, n, codigo);

    free(v);
    return 0;
}