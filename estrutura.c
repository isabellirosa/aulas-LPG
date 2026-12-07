#include <stdio.h>
#include <string.h>

struct Produto
{
  int codigo;
  char descricao[20];
  float preco;
};

int main()
{
  int n;
  printf("Digite quantos produtos deseja adicionar: ");
  scanf("%d", &n);
  struct Produto v[n];
  
  for (int i = 0; i < n; i++)
  {
    printf("Produto %d:\n", i + 1);
    printf("codigo: ");
    scanf("%d", &v[i].codigo);
    printf("descricao: ");
    getchar(); // Consome o \n que ficou do scanf anterior
    fgets(v[i].descricao, sizeof(v[i].descricao), stdin);
    v[i].descricao[strcspn(v[i].descricao, "\n")] = '\0';
    printf("preco: ");
    scanf("%f", &v[i].preco);
  }
  for (int i = 0; i < n; i++)
  {
    printf("Dados do Produto %d:\n", i + 1);
    printf("Código: %d\n", v[i].codigo);
    printf("Descrição: %s\n", v[i].descricao);
    printf("Preço: R$%.2f\n\n", v[i].preco);
  }

  float valor;
  printf("Digite um valor: ");
  scanf("%f", &valor);

  printf("Produtos com valores menores que os valor informado: \n");
  for (int i = 0; i < n; i++)
  {
    if (v[i].preco < valor)
    {
      printf("Dados do Produto %d:\n", i + 1);
      printf("Código: %d\n", v[i].codigo);
      printf("Descrição: %s\n", v[i].descricao);
      printf("Preço: R$%.2f\n\n", v[i].preco);
    }
  }

  return 0;
}