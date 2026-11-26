#include "pokelista.h"
#include "pokemon.h"
#include "centropesquisa.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

//Tratamento de Erros
#define ERRO 1
#define SUCCESS 0

//Para melhor entendimento da escolha de algoritmos de ordenaçao
#define SORT_OPTION 2
#define SORT_NAMEMAX 20
#define SIMPLES 0
#define SOFISTICADO 1

#define BUBBLESORT 1
#define SELECTIONSORT 2

#define QUICKSORT 3
#define SHELLSORT 4

void ImprimeMetricas(char sort_name[],long long int movdef,long long int compdef,long long int movdes,long long int compdes, float tempo){
    printf("\n\n--------- Desempenho do %s ---------\n\n",sort_name);
    printf("Movimentacoes devido o Algoritmo: %lld\n",movdef);
    printf("Movimentacoes devido ao criterio de desempate: %lld\n",movdes);
    printf("\nComparacoes devido o Algoritmo: %lld\n",compdef);
    printf("Comparacoes devido ao criterio de desempate: %lld\n",compdes);
    printf("\nComparacoes Totais: %lld\nMovimentacoes Totais: %lld\n",compdef + compdes, movdef + movdes);
    printf("Tempo de Execucao: %0.5f\n",tempo);
}

void ImprimeResultado(FILE* saida,CentroPesquisa *Pokecenter,char sortname[],int sort_complex){
    fprintf(saida,"============================\n Pokemons ordenados com %s \n============================\n\n",sortname);
    if(sort_complex == SIMPLES){
        ImprimeCPSimples(Pokecenter,saida);
    }else if(sort_complex == SOFISTICADO){
        ImprimeCPSofisticado(Pokecenter,saida);
    }
}

int Menu_Sofisticado(){
    int comando = 0;
    while(comando != 3 && comando != 4){
        printf("===========================\n  Algoritmos de ordenacao Sofisticados\n===========================\n\n");
        printf("[1] - QuickSort\n");
        printf("[2] - ShellSort\n");

        printf("\nDigite qual destes voce quer usar: ");
        scanf("%d",&comando);
        getchar();
        printf("\n");
        if(comando != 1 && comando != 2){
            printf("comando invalido... Tente novamente\n\n");
            continue;
        }
        comando += 2;
    }
    return comando;
}
int Menu_Simples(){
    int comando = 0;
    while(comando != 1 && comando != 2){
        printf("===========================\n  Algoritmos de ordenacao Simples\n===========================\n\n");
        printf("[1] - BubbleSort\n");
        printf("[2] - SelectionSort\n");

        printf("\nDigite qual destes voce quer usar: ");
        scanf("%d",&comando);
        getchar();
        printf("\n");
        if(comando != 1 && comando != 2){
            printf("comando invalido... Tente novamente\n\n");
            continue;
        }
    }
    return comando;
}


void EncerrarPrograma(){
    printf("\n\npressione ENTER para encerrar o programa...");
    getchar();
}

//Funçao de Ler o Arquivo e guarda os pokemons dentro de uma lista
int ler_entrada(FILE *arquivo, CentroPesquisa *PokeCenter,int *tamanho){
    
    //variaveis
    TipoPokemon pok_entrada;
    int num_pokedex, num_poder;
    char poke_name[TAM_NOMEP];
    char poke_tipo[TAM_TIPO];

    //Variaveis para tratar de erros
    int registros = 0;
    int iteracoes = 0;

    //Lendo o tamanho da lista Vetor
    
    if((registros = fscanf(arquivo,"%d",tamanho)) == EOF || registros != 1){
        printf("\nOcorreu um erro...\nNao foi possivel ler o numero de pokemons do arquivo");
        return ERRO;
    }
    if(*tamanho <= 0){
        printf("\nOcorreu um erro...\nNumero de pokemons do arquivo dado como zero ou negativo");
        return ERRO;
    }
    if(InicializaCP(PokeCenter,*tamanho)){
        printf("\nOcorreu um erro...\nNao foi possivel inicializar as listas do Centro de Pesquisa");
        return ERRO;
    }
        

    while(iteracoes < *tamanho &&((registros = fscanf(arquivo,"%d %29s %19s %d",&num_pokedex,poke_name,poke_tipo,&num_poder)) != EOF)){
        if(registros != 4){
            printf("\nOcorreu um erro...\nhouve uma falha ao ler os dados dos pokemons");
            LiberaListaCP(PokeCenter);
            return ERRO;
        }
        //Setando as especificaçoes do pokemon
        setPokeNumero(&pok_entrada,num_pokedex);
        setPokePoder(&pok_entrada,num_poder);
        setPokeTipo(&pok_entrada,poke_tipo);
        setPokeNome(&pok_entrada,poke_name);

        //Inserindo o pokemon na lista
        InserePokemonCP(PokeCenter,&pok_entrada);
        iteracoes++;
    }

    //Tratando de erros:
    if(iteracoes != *tamanho){
        printf("\nOcorreu um erro...\nNumerod de pokemons esperado: %d\nNumero de pokemons lidos: %d",*tamanho,iteracoes);
        LiberaListaCP(PokeCenter);
        return ERRO;
    }
    //Retorno com sucesso
    return SUCCESS;
}


int main(){
    //Lista
    CentroPesquisa *PokeCenter;
    PokeCenter = (CentroPesquisa*) malloc(sizeof(CentroPesquisa));
    if(PokeCenter == NULL){
        printf("Ocorreu um erro ao alocar dinamicamente o Centro de Pesquisa.");

        //Encerrando o Programa
        free(PokeCenter);
        EncerrarPrograma();
        return ERRO;
    }
    
    //Criando o arquivo e verificando se o fopen foi valido
    char arquivo_name[TAM_ARQUIVO];
    printf("Digite o nome do arquivo de Teste: ");
    //%99s TAM_ARQUIVO - 1, para evitar estouro
    scanf("%99s",arquivo_name);
    getchar();

    FILE* arquivo;
    arquivo = fopen(arquivo_name, "r");
    if(arquivo == NULL){
        char caminho[TAM_ARQUIVO + 3];
        snprintf(caminho,sizeof(caminho), "../%s",arquivo_name);
        arquivo = fopen(caminho, "r");
    }
    if(arquivo == NULL){
        printf("Ocorreu um erro ao abrir o arquivo: %s",arquivo_name);

        //Encerrando o Programa
        free(PokeCenter);
        EncerrarPrograma();
        return ERRO;
    }
    //Lendo o Arquivo e anotando o numero de pokemons listados no arquivo
    int num_pokemons;
    if(ler_entrada(arquivo,PokeCenter,&num_pokemons)){

        //Encerrando o Programa
        fclose(arquivo);
        free(PokeCenter);
        EncerrarPrograma();
        return ERRO;
    }
    fclose(arquivo);

    //Menu interativo para selecionar os algoritmos de ordenaçao
    int comando[SORT_OPTION];
    comando[SIMPLES] = Menu_Simples();
    comando[SOFISTICADO] = Menu_Sofisticado();

    //Selecionando o algoritmo de ordenaçao, ordenando os pokemons e calculando o desempenho
    
    //Criando o arquivo de saida e verificando se foi possivel
    FILE* saida_simples;
    FILE* saida_sofisticado;
    saida_simples = fopen("../" NOME_SAIDA_SI, "w");
    saida_sofisticado = fopen("../" NOME_SAIDA_SF, "w");
    if(saida_sofisticado == NULL || saida_simples == NULL){
        if(saida_simples == NULL && saida_sofisticado == NULL){
            printf("Ocorreu um erro ao abrir os 2 arquivos %s, %s",NOME_SAIDA_SF,NOME_SAIDA_SI);
        }
        else if(saida_simples == NULL){
            printf("Ocorreu um erro ao abrir o arquivo: %s",NOME_SAIDA_SI);
            fclose(saida_sofisticado);
        }else {
            printf("Ocorreu um erro ao abrir o arquivo: %s",NOME_SAIDA_SF);
            fclose(saida_simples);
        }
        

        //Encerrando o Programa
        LiberaListaCP(PokeCenter);
        free(PokeCenter);
        EncerrarPrograma();
        return ERRO;
    }
    //Variaveis para calcular o desempenho
    long long int movdef,compdef,movdes,compdes;
    clock_t tempo_total;
    
    for(int i = 0; i < SORT_OPTION; i++){
        char name_sort[SORT_NAMEMAX];
        movdef = 0;
        movdes = 0;
        compdef = 0;
        compdes = 0;
        switch(comando[i]){
            //Simples
            case BUBBLESORT:
                printf("Ordenando com o BubbleSort...\n");
                BubbleSort(PokeCenter,num_pokemons,&movdef,&compdef,&movdes,&compdes,&tempo_total);
                strcpy(name_sort,"BubbleSort");
                break;
            case SELECTIONSORT:
                printf("Ordenando com o SelectionSort...\n");
                SelectionSort(PokeCenter,num_pokemons,&movdef,&compdef,&compdes,&tempo_total);
                strcpy(name_sort,"SelectionSort");
                break; 
            //Sofisticados
            case QUICKSORT:
                printf("Ordenando com o QuickSort...\n");
                QuickSort(PokeCenter,num_pokemons,&movdef,&compdef,&movdes,&compdes,&tempo_total);
                strcpy(name_sort,"QuickSort");
                break;
            case SHELLSORT:
                printf("Ordenando com o ShellSort...\n");
                ShellSort(PokeCenter,num_pokemons,&movdef,&compdef,&movdes,&compdes,&tempo_total);
                strcpy(name_sort,"ShellSort");
                break;
            default:
                //Encerrando o Programa
                printf("Ocorreu um erro ao selecionar o algoritmo de ordenacao...");
                fclose(saida_sofisticado);
                fclose(saida_simples);
                LiberaListaCP(PokeCenter);
                free(PokeCenter);
                EncerrarPrograma();
                return ERRO;
        }
        if(i == SIMPLES){
            ImprimeResultado(saida_simples,PokeCenter,name_sort,i);
        }else if(i == SOFISTICADO){
            ImprimeResultado(saida_sofisticado,PokeCenter,name_sort,i);
        }
        ImprimeMetricas(name_sort,movdef,compdef,movdes,compdes,(float)tempo_total/(float)CLOCKS_PER_SEC);
    }
    printf("\n\nPrograma bem sucedido..");
    EncerrarPrograma();
    fclose(saida_sofisticado);
    fclose(saida_simples);
    LiberaListaCP(PokeCenter);
    free(PokeCenter);
    
    return 0; 
}
