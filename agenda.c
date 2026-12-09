#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Data
{
    int dia;
    int mes;
    int ano;
};

struct Horario
{
    int hora;
    int minuto;
};

struct Evento
{
    struct Data data;
    struct Horario horarioInicio;
    struct Horario horarioFim;
    char descricao[50];
    char local[50];
};

int diasNoMes(int mes, int ano)
{
    if (mes == 2)
    {
        if ((ano % 400 == 0) || (ano % 4 == 0 && ano % 100 != 0))
            return 29;
        return 28;
    }

    if (mes == 4 || mes == 6 || mes == 9 || mes == 11)
        return 30;

    return 31;
}

int verifica(struct Evento novo, int quantidade, struct Evento *eventos)
{
    int verificador = 0;

    if (novo.data.ano < 1)
    {
        verificador = 1;
        printf("Ano invalido\n");
    }

    if (novo.data.mes < 1 || novo.data.mes > 12)
    {
        verificador = 1;
        printf("Mes invalido\n");
    }
    else if (novo.data.ano >= 1 &&
             (novo.data.dia < 1 || novo.data.dia > diasNoMes(novo.data.mes, novo.data.ano)))
    {
        verificador = 1;
        printf("Dia invalido\n");
    }

    if (novo.horarioInicio.hora < 0 || novo.horarioInicio.hora > 23)
    {
        verificador = 1;
        printf("Hora inicial invalida\n");
    }

    if (novo.horarioInicio.minuto < 0 || novo.horarioInicio.minuto > 59)
    {
        verificador = 1;
        printf("Minuto inicial invalido\n");
    }

    if (novo.horarioFim.hora < 0 || novo.horarioFim.hora > 23)
    {
        verificador = 1;
        printf("Hora final invalida\n");
    }

    if (novo.horarioFim.minuto < 0 || novo.horarioFim.minuto > 59)
    {
        verificador = 1;
        printf("Minuto final invalido\n");
    }

    int inicio = novo.horarioInicio.hora * 60 + novo.horarioInicio.minuto;
    int fim = novo.horarioFim.hora * 60 + novo.horarioFim.minuto;

    if (fim <= inicio)
    {
        verificador = 1;
        printf("Erro: horario final deve ser posterior ao inicial\n");
    }

    if (verificador == 0)
    {
        for (int i = 0; i < quantidade; i++)
        {
            if (eventos[i].data.dia == novo.data.dia &&
                eventos[i].data.mes == novo.data.mes &&
                eventos[i].data.ano == novo.data.ano)
            {
                int inicioExistente = eventos[i].horarioInicio.hora * 60 +
                                      eventos[i].horarioInicio.minuto;

                int fimExistente = eventos[i].horarioFim.hora * 60 +
                                   eventos[i].horarioFim.minuto;

                if (inicio < fimExistente && inicioExistente < fim)
                {
                    verificador = 1;
                    printf("Erro: nao e possivel ter dois eventos no mesmo horario\n");
                }
            }
        }
    }

    return verificador;
}

void ordenarEventos(struct Evento *eventos, int *quantidade)
{
    for (int i = 0; i < *quantidade; i++)
    {
        for (int j = 0; j < *quantidade - i - 1; j++)
        {
            struct Evento aux;

            if (eventos[j].data.ano > eventos[j + 1].data.ano)
            {
                aux = eventos[j + 1];
                eventos[j + 1] = eventos[j];
                eventos[j] = aux;
            }
            else if (eventos[j].data.ano == eventos[j + 1].data.ano)
            {
                if (eventos[j].data.mes > eventos[j + 1].data.mes)
                {
                    aux = eventos[j + 1];
                    eventos[j + 1] = eventos[j];
                    eventos[j] = aux;
                }
                else if (eventos[j].data.mes == eventos[j + 1].data.mes)
                {
                    if (eventos[j].data.dia > eventos[j + 1].data.dia)
                    {
                        aux = eventos[j + 1];
                        eventos[j + 1] = eventos[j];
                        eventos[j] = aux;
                    }
                    else if (eventos[j].data.dia == eventos[j + 1].data.dia)
                    {
                        if (eventos[j].horarioInicio.hora > eventos[j + 1].horarioInicio.hora)
                        {
                            aux = eventos[j + 1];
                            eventos[j + 1] = eventos[j];
                            eventos[j] = aux;
                        }
                        else if (eventos[j].horarioInicio.hora == eventos[j + 1].horarioInicio.hora)
                        {
                            if (eventos[j].horarioInicio.minuto > eventos[j + 1].horarioInicio.minuto)
                            {
                                aux = eventos[j + 1];
                                eventos[j + 1] = eventos[j];
                                eventos[j] = aux;
                            }
                        }
                    }
                }
            }
        }
    }
}

int cadastrarEventos(struct Evento **eventos, int *quantidade)
{
    struct Evento novo;

    printf("Digite o dia: ");
    if (scanf("%d", &novo.data.dia) != 1)
        return -1;

    printf("Digite o mes: ");
    if (scanf("%d", &novo.data.mes) != 1)
        return -1;

    printf("Digite o ano: ");
    if (scanf("%d", &novo.data.ano) != 1)
        return -1;

    printf("Digite a hora de inicio: ");
    if (scanf("%d", &novo.horarioInicio.hora) != 1)
        return -1;

    printf("Digite o minuto de inicio: ");
    if (scanf("%d", &novo.horarioInicio.minuto) != 1)
        return -1;

    printf("Digite a hora de fim: ");
    if (scanf("%d", &novo.horarioFim.hora) != 1)
        return -1;

    printf("Digite o minuto de fim: ");
    if (scanf("%d", &novo.horarioFim.minuto) != 1)
        return -1;

    printf("Digite a descricao: ");
    if (scanf(" %49[^\n]", novo.descricao) != 1)
        return -1;

    printf("Digite o local: ");
    if (scanf(" %49[^\n]", novo.local) != 1)
        return -1;

    if (verifica(novo, *quantidade, *eventos) == 0)
    {
        struct Evento *aux;

        aux = realloc(*eventos, sizeof(struct Evento) * (*quantidade + 1));

        if (aux == NULL)
        {
            printf("Erro ao alocar memoria!\n");
            return -1;
        }

        *eventos = aux;
        (*eventos)[*quantidade] = novo;
        (*quantidade)++;
    }
    else
    {
        printf("Erro ao cadastrar evento!\n");
        return -1;
    }

    ordenarEventos(*eventos, quantidade);

    return 0;
}

void mostrarEventos(struct Evento *eventos, int *quantidade)
{
    if ((*quantidade) == 0)
    {
        printf("\nNao ha nenhum evento na agenda!\n");
    }
    else
    {
        printf("\nLISTA DE EVENTOS:\n");
        for (int i = 0; i < (*quantidade); i++)
        {
            printf("\nEvento %d:\n", i + 1);
            printf("Data: %02d/%02d/%d\n", eventos[i].data.dia, eventos[i].data.mes, eventos[i].data.ano);
            printf("Horario: %02d:%02d as %02d:%02d\n", eventos[i].horarioInicio.hora, eventos[i].horarioInicio.minuto, eventos[i].horarioFim.hora, eventos[i].horarioFim.minuto);
            printf("Descricao: %s\n", eventos[i].descricao);
            printf("Local: %s\n", eventos[i].local);
        }
    }
}

void dataEventos(struct Evento *eventos, int *quantidade, struct Data data)
{
    int encontrou = 0;

    if (*quantidade == 0)
    {
        printf("A agenda esta vazia!\n");
        return;
    }

    for (int i = 0; i < *quantidade; i++)
    {
        if (eventos[i].data.dia == data.dia &&
            eventos[i].data.mes == data.mes &&
            eventos[i].data.ano == data.ano)
        {
            printf("\nEvento encontrado:\n");
            printf("Data: %02d/%02d/%04d\n", eventos[i].data.dia,
                   eventos[i].data.mes, eventos[i].data.ano);
            printf("Inicio: %02d:%02d\n", eventos[i].horarioInicio.hora,
                   eventos[i].horarioInicio.minuto);
            printf("Fim: %02d:%02d\n", eventos[i].horarioFim.hora,
                   eventos[i].horarioFim.minuto);
            printf("Descricao: %s\n", eventos[i].descricao);
            printf("Local: %s\n", eventos[i].local);
            encontrou = 1;
        }
    }

    if (encontrou == 0)
        printf("Nenhum evento encontrado nessa data.\n");
}

void descricaoEventos(struct Evento *eventos, int *quantidade, char *descricao)
{
    int encontrou = 0;

    if (*quantidade == 0)
    {
        printf("A agenda esta vazia!\n");
        return;
    }

    for (int i = 0; i < *quantidade; i++)
    {
        if (strcmp(eventos[i].descricao, descricao) == 0)
        {
            printf("\nEvento encontrado:\n");
            printf("Data: %02d/%02d/%04d\n", eventos[i].data.dia,
                   eventos[i].data.mes, eventos[i].data.ano);
            printf("Inicio: %02d:%02d\n", eventos[i].horarioInicio.hora,
                   eventos[i].horarioInicio.minuto);
            printf("Fim: %02d:%02d\n", eventos[i].horarioFim.hora,
                   eventos[i].horarioFim.minuto);
            printf("Descricao: %s\n", eventos[i].descricao);
            printf("Local: %s\n", eventos[i].local);
            encontrou = 1;
        }
    }

    if (encontrou == 0)
        printf("Nenhum evento encontrado com essa descricao.\n");
}

int removerEvento(struct Evento **eventos, int *quantidade)
{
    if (*quantidade == 0)
    {
        printf("\nNao ha nenhum evento para ser excluido\n");
        return -1;
    }

    struct Data data;
    struct Horario horario;

    printf("Digite o dia do evento que deseja remover: ");
    scanf("%d", &data.dia);

    printf("Digite o mes do evento que deseja remover: ");
    scanf("%d", &data.mes);

    printf("Digite o ano do evento que deseja remover: ");
    scanf("%d", &data.ano);

    printf("Digite a hora inicial do evento: ");
    scanf("%d", &horario.hora);

    printf("Digite o minuto inicial do evento: ");
    scanf("%d", &horario.minuto);

    int indice = -1;

    for (int i = 0; i < *quantidade; i++)
    {
        if ((*eventos)[i].data.dia == data.dia &&
            (*eventos)[i].data.mes == data.mes &&
            (*eventos)[i].data.ano == data.ano &&
            (*eventos)[i].horarioInicio.hora == horario.hora &&
            (*eventos)[i].horarioInicio.minuto == horario.minuto)
        {
            indice = i;
            break;
        }
    }

    if (indice == -1)
    {
        printf("Evento nao encontrado!\n");
        return -1;
    }

    for (int i = indice; i < *quantidade - 1; i++)
    {
        (*eventos)[i] = (*eventos)[i + 1];
    }

    (*quantidade)--;

    if (*quantidade == 0)
    {
        free(*eventos);
        *eventos = NULL;
    }
    else
    {
        struct Evento *aux = realloc(*eventos, sizeof(struct Evento) * (*quantidade));

        if (aux != NULL)
            *eventos = aux;
        /* Se realloc falhar, o vetor original continua valido. */
    }

    printf("Evento removido com sucesso!\n");
    return 0;
}

int salvarEventos(struct Evento *eventos, int *quantidade)
{
    FILE *wf = fopen("saida.txt", "wt");

    if (wf == NULL)
    {
        printf("Erro ao abrir arquivo para salvar!\n");
        return -1;
    }

    for (int i = 0; i < *quantidade; i++)
    {
        fprintf(wf, "%02d\n", eventos[i].data.dia);
        fprintf(wf, "%02d\n", eventos[i].data.mes);
        fprintf(wf, "%d\n", eventos[i].data.ano);
        fprintf(wf, "%02d\n", eventos[i].horarioInicio.hora);
        fprintf(wf, "%02d\n", eventos[i].horarioInicio.minuto);
        fprintf(wf, "%02d\n", eventos[i].horarioFim.hora);
        fprintf(wf, "%02d\n", eventos[i].horarioFim.minuto);
        fprintf(wf, "%s\n", eventos[i].descricao);
        fprintf(wf, "%s\n", eventos[i].local);
    }

    fclose(wf);
    return 0;
}

int main(void)
{
    struct Evento *eventos = NULL;
    struct Evento novo;
    int qntd = 0;

    FILE *f = fopen("saida.txt", "rt");

    if (f != NULL)
    {
        int x = fscanf(f, "%d", &novo.data.dia);

        while (x == 1)
        {
            int campos = fscanf(f, "%d %d %d %d %d %d %49[^\n] %49[^\n]",
                                &novo.data.mes,
                                &novo.data.ano,
                                &novo.horarioInicio.hora,
                                &novo.horarioInicio.minuto,
                                &novo.horarioFim.hora,
                                &novo.horarioFim.minuto,
                                novo.descricao,
                                novo.local);

            if (campos != 8)
            {
                printf("Erro na leitura do evento. Verifique o arquivo.\n");
                break;
            }

            if (verifica(novo, qntd, eventos) == 0)
            {
                struct Evento *aux = realloc(eventos, sizeof(struct Evento) * (qntd + 1));

                if (aux == NULL)
                {
                    printf("Erro ao alocar memoria!\n");
                    break;
                }

                eventos = aux;
                eventos[qntd] = novo;
                qntd++;
            }
            else
            {
                printf("Erro: o arquivo possui um evento invalido!\n");
                break;
            }

            x = fscanf(f, "%d", &novo.data.dia);
        }

        fclose(f);
    }

    ordenarEventos(eventos, &qntd);

    int menu = 0;
    int opcao = 0;
    struct Data dataSelecionada;
    char descricaoSelecionada[50];

    while (menu == 0)
    {
        printf("\nMENU:\n");
        printf("Selecione a opcao da acao desejada:\n");
        printf("1-Cadastrar\n");
        printf("2-Mostrar todos os eventos da agenda\n");
        printf("3-Dada uma data, mostrar todos os eventos dessa data\n");
        printf("4-Dada uma descricao, mostrar todos os eventos com essa descricao\n");
        printf("5-Remover evento\n");
        printf("6-Sair\n");

        if (scanf("%d", &opcao) != 1)
        {
            printf("Entrada invalida!\n");
            break;
        }

        if (opcao < 1 || opcao > 6)
        {
            printf("Opcao invalida, digite outro numero\n");
        }
        else if (opcao == 1)
        {
            if (cadastrarEventos(&eventos, &qntd) == 0)
                printf("Evento cadastrado com sucesso!\n");
        }
        else if (opcao == 2)
        {
            mostrarEventos(eventos, &qntd);
        }
        else if (opcao == 3)
        {
            printf("Digite o dia desejado: ");
            scanf("%d", &dataSelecionada.dia);

            printf("Digite o mes desejado: ");
            scanf("%d", &dataSelecionada.mes);

            printf("Digite o ano desejado: ");
            scanf("%d", &dataSelecionada.ano);

            dataEventos(eventos, &qntd, dataSelecionada);
        }
        else if (opcao == 4)
        {
            printf("Digite a descricao desejada:\n");
            if (scanf(" %49[^\n]", descricaoSelecionada) == 1)
                descricaoEventos(eventos, &qntd, descricaoSelecionada);
            else
                printf("Descricao invalida!\n");
        }
        else if (opcao == 5)
        {
            removerEvento(&eventos, &qntd);
        }
        else if (opcao == 6)
        {
            if (salvarEventos(eventos, &qntd) == 0)
                menu = 1;
        }
    }

    free(eventos);
    return 0;
}