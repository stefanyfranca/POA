#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

#include "../include/menu.h"
#include "../include/diff.h"
#include "../include/pipeline.h"

#define ANSI_VERMELHO "\033[31m"
#define ANSI_VERDE    "\033[32m"
#define ANSI_CIANO    "\033[36m"
#define ANSI_AMARELO  "\033[33m"
#define ANSI_RESET    "\033[0m"
#define ANSI_NEGRITO  "\033[1m"

void configurar_console(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void pausar(void) {
    if (feof(stdin)) return;
    printf(ANSI_AMARELO "\nPressione [ENTER] para continuar..." ANSI_RESET);
    limpar_buffer();
}

void fluxo_diff(void) {
    int opcao = 0;

    printf("\n" ANSI_CIANO ANSI_NEGRITO "--- DIFF DE CODIGO (LCS) ---" ANSI_RESET "\n");
    printf("1. Escrever no terminal\n");
    printf("2. Carregar arquivo existente (.txt)\n");
    printf("0. Voltar ao menu principal\n");
    printf("Escolha uma opcao: ");

    if (scanf("%d", &opcao) != 1) {
        limpar_buffer();
        printf(ANSI_VERMELHO "Opcao invalida!\n" ANSI_RESET);
        return;
    }
    limpar_buffer();

    if (opcao == 0) return;

    char **linhasA = NULL;
    char **linhasB = NULL;
    int m = 0, n = 0;

    if (opcao == 1) {
        printf("\nQuantas linhas tem a Versao A? ");
        if (scanf("%d", &m) != 1 || m <= 0) {
            limpar_buffer();
            printf("Quantidade invalida.\n");
            return;
        }
        limpar_buffer();

        linhasA = (char **)malloc(m * sizeof(char *));
        char buffer[1024];
        printf("Digite as %d linhas da Versao A:\n", m);
        for (int i = 0; i < m; i++) {
            printf("A[%d]: ", i + 1);
            if (fgets(buffer, sizeof(buffer), stdin)) {
                buffer[strcspn(buffer, "\r\n")] = '\0';
                linhasA[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
                strcpy(linhasA[i], buffer);
            } else {
                linhasA[i] = (char *)calloc(1, sizeof(char));
            }
        }

        printf("\nQuantas linhas tem a Versao B? ");
        if (scanf("%d", &n) != 1 || n <= 0) {
            limpar_buffer();
            liberar_linhas(linhasA, m);
            printf("Quantidade invalida.\n");
            return;
        }
        limpar_buffer();

        linhasB = (char **)malloc(n * sizeof(char *));
        printf("Digite as %d linhas da Versao B:\n", n);
        for (int i = 0; i < n; i++) {
            printf("B[%d]: ", i + 1);
            if (fgets(buffer, sizeof(buffer), stdin)) {
                buffer[strcspn(buffer, "\r\n")] = '\0';
                linhasB[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
                strcpy(linhasB[i], buffer);
            } else {
                linhasB[i] = (char *)calloc(1, sizeof(char));
            }
        }
    } else if (opcao == 2) {
        char caminhoA[260];
        char caminhoB[260];

        printf("Caminho do arquivo da Versao A [Enter = exemplos/versao_a.txt]: ");
        if (!fgets(caminhoA, sizeof(caminhoA), stdin)) return;
        caminhoA[strcspn(caminhoA, "\r\n")] = '\0';
        if (strlen(caminhoA) == 0) strcpy(caminhoA, "exemplos/versao_a.txt");

        printf("Caminho do arquivo da Versao B [Enter = exemplos/versao_b.txt]: ");
        if (!fgets(caminhoB, sizeof(caminhoB), stdin)) return;
        caminhoB[strcspn(caminhoB, "\r\n")] = '\0';
        if (strlen(caminhoB) == 0) strcpy(caminhoB, "exemplos/versao_b.txt");

        linhasA = carregar_linhas_de_arquivo(caminhoA, &m);
        linhasB = carregar_linhas_de_arquivo(caminhoB, &n);

        if (!linhasA || !linhasB || m == 0 || n == 0) {
            printf(ANSI_VERMELHO "Erro: Nao foi possivel abrir os arquivos especificados ('%s' e '%s').\n" ANSI_RESET, caminhoA, caminhoB);
            if (linhasA) liberar_linhas(linhasA, m);
            if (linhasB) liberar_linhas(linhasB, n);
            pausar();
            return;
        }
        printf(ANSI_VERDE "[OK] Arquivos carregados (Versao A: %d linhas, Versao B: %d linhas).\n" ANSI_RESET, m, n);
    } else {
        printf(ANSI_VERMELHO "Opcao invalida.\n" ANSI_RESET);
        return;
    }

    int ver_matriz = 1;
    printf("\nDeseja exibir a matriz DP? (1-Sim / 0-Nao): ");
    if (scanf("%d", &ver_matriz) != 1) {
        ver_matriz = 1;
    }
    limpar_buffer();

    executar_diff(linhasA, m, linhasB, n, ver_matriz);

    liberar_linhas(linhasA, m);
    liberar_linhas(linhasB, n);
    pausar();
}

void fluxo_pipeline(void) {
    int opcao = 0;

    printf("\n" ANSI_CIANO ANSI_NEGRITO "--- AGENDAMENTO CI/CD (GULOSO) ---" ANSI_RESET "\n");
    printf("1. Escrever no terminal\n");
    printf("2. Carregar arquivo existente (.txt)\n");
    printf("0. Voltar ao menu principal\n");
    printf("Escolha uma opcao: ");

    if (scanf("%d", &opcao) != 1) {
        limpar_buffer();
        printf(ANSI_VERMELHO "Opcao invalida!\n" ANSI_RESET);
        return;
    }
    limpar_buffer();

    if (opcao == 0) return;

    Pipeline *pipelines = NULL;
    int total = 0;

    if (opcao == 1) {
        printf("Quantos pipelines deseja cadastrar? ");
        if (scanf("%d", &total) != 1 || total <= 0) {
            limpar_buffer();
            printf("Quantidade invalida.\n");
            return;
        }
        limpar_buffer();

        pipelines = (Pipeline *)malloc(total * sizeof(Pipeline));
        for (int i = 0; i < total; i++) {
            pipelines[i].id = i + 1;
            printf("\n--- Pipeline #%d ---\n", i + 1);
            printf("Nome do desenvolvedor / servico: ");
            if (!fgets(pipelines[i].dev, sizeof(pipelines[i].dev), stdin)) {
                strcpy(pipelines[i].dev, "Dev");
            }
            pipelines[i].dev[strcspn(pipelines[i].dev, "\r\n")] = '\0';

            char str_ini[10], str_fim[10];
            printf("Horario de inicio (HH:MM): ");
            if (!fgets(str_ini, sizeof(str_ini), stdin)) strcpy(str_ini, "08:00");
            str_ini[strcspn(str_ini, "\r\n")] = '\0';

            printf("Horario de termino (HH:MM): ");
            if (!fgets(str_fim, sizeof(str_fim), stdin)) strcpy(str_fim, "09:00");
            str_fim[strcspn(str_fim, "\r\n")] = '\0';

            pipelines[i].inicio = hhmm_para_minutos(str_ini);
            pipelines[i].fim = hhmm_para_minutos(str_fim);

            if (pipelines[i].fim <= pipelines[i].inicio) {
                printf(ANSI_AMARELO "Aviso: Ajustando horario de fim para inicio + 30 min.\n" ANSI_RESET);
                pipelines[i].fim = pipelines[i].inicio + 30;
            }
        }
    } else if (opcao == 2) {
        char caminho[260];
        printf("Caminho do arquivo de pipelines [Enter = exemplos/pipelines.txt]: ");
        if (!fgets(caminho, sizeof(caminho), stdin)) return;
        caminho[strcspn(caminho, "\r\n")] = '\0';
        if (strlen(caminho) == 0) strcpy(caminho, "exemplos/pipelines.txt");

        pipelines = carregar_pipelines_de_arquivo(caminho, &total);
        if (!pipelines || total == 0) {
            printf(ANSI_VERMELHO "Erro: Nao foi possivel abrir o arquivo '%s' ou o formato esta incorreto.\n" ANSI_RESET, caminho);
            printf("Verifique se o arquivo existe e segue o formato: id;nome_dev;HH:MM;HH:MM\n");
            if (pipelines) free(pipelines);
            pausar();
            return;
        }
        printf(ANSI_VERDE "[OK] Arquivo carregado com sucesso (%d pipelines encontrados)!\n" ANSI_RESET, total);
    } else {
        printf(ANSI_VERMELHO "Opcao invalida.\n" ANSI_RESET);
        return;
    }

    int detalhado = 1;
    printf("\nDeseja exibir o passo a passo da escolha gulosa? (1-Sim / 0-Nao): ");
    if (scanf("%d", &detalhado) != 1) {
        detalhado = 1;
    }
    limpar_buffer();

    executar_agendamento(pipelines, total, detalhado);
    free(pipelines);
    pausar();
}

void menu_principal(void) {
    int opcao = -1;

    do {
        printf("\n========================================================================\n");
        printf("     SISTEMA DE CONTROLE DE VERSAO & CI/CD - BACKEND ENGINE             \n");
        printf("========================================================================\n");
        printf("1. Diff de Codigo (Programacao Dinamica - LCS)\n");
        printf("2. Agendamento CI/CD (Algoritmo Guloso)\n");
        printf("0. Sair\n");
        printf("------------------------------------------------------------------------\n");
        printf("Selecione uma opcao: ");

        int res = scanf("%d", &opcao);
        if (res == EOF) break;
        if (res != 1) {
            limpar_buffer();
            printf(ANSI_VERMELHO "Opcao invalida! Digite um numero.\n" ANSI_RESET);
            opcao = -1;
            continue;
        }
        limpar_buffer();

        switch (opcao) {
            case 1:
                fluxo_diff();
                break;
            case 2:
                fluxo_pipeline();
                break;
            case 0:
                printf("\n" ANSI_VERDE "Programa encerrado com sucesso.\n" ANSI_RESET);
                break;
            default:
                printf(ANSI_VERMELHO "Opcao invalida.\n" ANSI_RESET);
                break;
        }
    } while (opcao != 0);
}
