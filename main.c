#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JOGADORES 20
#define ARQUIVO_DADOS "jogadores.txt"

typedef struct {
    int id;
    char nome[50];
    int pontos;
} Jogador;

int buscarPorId(Jogador jogadores[], int quantidade, int id) {
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].id == id) {
            return i; 
        }
    }
    return -1;
}

void cadastrarJogador(Jogador jogadores[], int *quantidade) {
    if (*quantidade >= MAX_JOGADORES) {
        printf("Limite maximo de %d jogadores atingido!\n", MAX_JOGADORES);
        return;
    }

    int novoId;
    printf("\n--- Cadastro de Jogador ---\n");
    printf("Digite o ID: ");
    scanf("%d", &novoId);

    if (buscarPorId(jogadores, *quantidade, novoId) != -1) {
        printf("Erro: Ja existe um jogador com este ID cadastrado!\n");
        return;
    }

    jogadores[*quantidade].id = novoId;
    
    printf("Digite o nome do jogador: ");
    scanf(" %[^\n]", jogadores[*quantidade].nome);
    
    printf("Digite os pontos do jogador: ");
    scanf("%d", &jogadores[*quantidade].pontos);

    (*quantidade)++;
    printf("Jogador cadastrado com sucesso!\n");
}

void listarJogadores(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum jogador cadastrado.\n");
        return;
    }
    printf("\n--- Lista de Jogadores ---\n");
    for (int i = 0; i < quantidade; i++) {
        printf("ID: %d | Nome: %s | Pontos: %d\n", jogadores[i].id, jogadores[i].nome, jogadores[i].pontos);
    }
}

void ordenarPorPontuacao(Jogador jogadores[], int quantidade) {
    if (quantidade <= 1) {
        printf("\nNao ha jogadores suficientes para ordenar.\n");
        return;
    }

    for (int i = 0; i < quantidade - 1; i++) {
        for (int j = 0; j < quantidade - i - 1; j++) {
            if (jogadores[j].pontos < jogadores[j+1].pontos) {
                Jogador temp = jogadores[j];
                jogadores[j] = jogadores[j+1];
                jogadores[j+1] = temp;
            }
        }
    }
    printf("\nRanking ordenado por pontuacao (ordem decrescente) com sucesso!\n");

    listarJogadores(jogadores, quantidade);
}

void exibirCampeao(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum jogador cadastrado para ser campeao.\n");
        return;
    }
    
    int indiceCampeao = 0;
    for (int i = 1; i < quantidade; i++) {
        if (jogadores[i].pontos > jogadores[indiceCampeao].pontos) {
            indiceCampeao = i;
        }
    }

    printf("\n--- CAMPEAO ATUAL ---\n");
    printf("Nome: %s\n", jogadores[indiceCampeao].nome);
    printf("Pontos: %d\n", jogadores[indiceCampeao].pontos);
    printf("ID: %d\n", jogadores[indiceCampeao].id);
    printf("---------------------------\n");
}

void salvarDados(Jogador jogadores[], int quantidade) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "w");
    if (arquivo == NULL) {
        printf("Aviso: Nao foi possivel salvar os dados no arquivo.\n");
        return;
    }
    for (int i = 0; i < quantidade; i++) {
        fprintf(arquivo, "%d;%s;%d\n", jogadores[i].id, jogadores[i].nome, jogadores[i].pontos);
    }
    fclose(arquivo);
}

void carregarDados(Jogador jogadores[], int *quantidade) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "r");
    if (arquivo == NULL) {
        return;
    }
    while (fscanf(arquivo, "%d;%49[^;];%d\n", &jogadores[*quantidade].id, jogadores[*quantidade].nome, &jogadores[*quantidade].pontos) == 3) {
        (*quantidade)++;
        if (*quantidade >= MAX_JOGADORES) break;
    }
    fclose(arquivo);
    if (*quantidade > 0) {
        printf("[INFO] Carregados %d jogadores do arquivo de backup.\n", *quantidade);
    }
}

void exibirMedia(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("\nNenhum jogador cadastrado para calcular media.\n");
        return;
    }
    
    int soma = 0;
    for (int i = 0; i < quantidade; i++) {
        soma += jogadores[i].pontos;
    }
    float media = (float)soma / quantidade;
    
    printf("\n--- Estatisticas ---\n");
    printf("Media de pontuacao geral: %.2f\n", media);
    printf("Jogadores acima da media:\n");
    
    int achou = 0;
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].pontos > media) {
            printf(" - %s (%d pontos)\n", jogadores[i].nome, jogadores[i].pontos);
            achou = 1;
        }
    }
    if (!achou) {
        printf("Nenhum jogador estritamente acima da media (pontuacoes iguais).\n");
    }
}

int main() {
    Jogador jogadores[MAX_JOGADORES];
    int quantidade = 0;
    int opcao, idBusca, indiceEncontrado;

    carregarDados(jogadores, &quantidade);

    do {
        printf("\n===================================\n");
        printf("   MINI SISTEMA DE RANKING (EAD)   \n");
        printf("===================================\n");
        printf("1 - Cadastrar jogador\n");
        printf("2 - Listar jogadores\n");
        printf("3 - Buscar jogador por ID\n");
        printf("4 - Ordenar ranking por pontuacao\n");
        printf("5 - Exibir campeao\n");
        printf("6 - Exibir media e jogadores acima da media (EXTRA)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1:
                cadastrarJogador(jogadores, &quantidade);
                salvarDados(jogadores, quantidade);
            case 2:
                listarJogadores(jogadores, quantidade);
                break;
            case 3:
                printf("Digite o ID que deseja buscar: ");
                scanf("%d", &idBusca);
                indiceEncontrado = buscarPorId(jogadores, quantidade, idBusca);
                if (indiceEncontrado != -1) {
                    printf("\n--- Jogador Encontrado ---\n");
                    printf("ID: %d | Nome: %s | Pontos: %d\n", 
                           jogadores[indiceEncontrado].id, 
                           jogadores[indiceEncontrado].nome, 
                           jogadores[indiceEncontrado].pontos);
                } else {
                    printf("Jogador com ID %d nao encontrado.\n", idBusca);
                }
                break;
            case 4:
                ordenarPorPontuacao(jogadores, quantidade);
                break;
            case 5:
                exibirCampeao(jogadores, quantidade);
                break;
            case 6:
                exibirMedia(jogadores, quantidade);
                break;
            case 0:
                printf("Saindo do sistema... Ate mais!\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while(opcao != 0);

    return 0;
}
