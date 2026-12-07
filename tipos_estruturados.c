#include <stdio.h>
#include <string.h>

struct data
{
  int dia;
  int mes;
  int ano;
};
struct pessoa{
    char nome[30];
    char telefone[20];
    struct data nascimento;
};
void le_pessoa( struct pessoa *p){
    gets(p->nome);
    gets(&p->nascimento.dia);
    le_data(&p->nascimento);
}
int main(){
 

  return 0;
}