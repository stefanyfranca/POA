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
#include "../include/cores.h"

void configurar_console(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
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
    printf(ANSI_ROSA_CLARO "\n  Pressione [ENTER] para continuar..." ANSI_RESET);
    limpar_buffer();
}

void fluxo_diff(void) {
    int opcao = 0;

    printf("\n  " ANSI_ROSA_FORTE ANSI_NEGRITO "DIFF DE CODIGO (LCS)" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  " ANSI_ROSA "[1]" ANSI_RESET " Escrever no terminal\n");
    printf("  " ANSI_ROSA "[2]" ANSI_RESET " Carregar arquivo existente\n");
    printf("  " ANSI_CINZA "[0]" ANSI_RESET " Voltar ao menu principal\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  Opcao > ");

    if (scanf("%d", &opcao) != 1) {
        limpar_buffer();
        printf(ANSI_VERMELHO "  Opcao invalida!\n" ANSI_RESET);
        return;
    }
    limpar_buffer();

    if (opcao == 0) return;

    char **linhasA = NULL;
    char **linhasB = NULL;
    int m = 0, n = 0;

    if (opcao == 1) {
        printf("\n  Quantas linhas tem a Versao A? ");
        if (scanf("%d", &m) != 1 || m <= 0) {
            limpar_buffer();
            printf(ANSI_VERMELHO "  Quantidade invalida.\n" ANSI_RESET);
            return;
        }
        limpar_buffer();

        linhasA = (char **)malloc(m * sizeof(char *));
        char buffer[1024];
        printf("  Digite as %d linhas da Versao A:\n", m);
        for (int i = 0; i < m; i++) {
            printf("  " ANSI_CINZA "A[%d]: " ANSI_RESET, i + 1);
            if (fgets(buffer, sizeof(buffer), stdin)) {
                buffer[strcspn(buffer, "\r\n")] = '\0';
                linhasA[i] = (char *)malloc((strlen(buffer) + 1) * sizeof(char));
                strcpy(linhasA[i], buffer);
            } else {
                linhasA[i] = (char *)calloc(1, sizeof(char));
            }
        }

        printf("\n  Quantas linhas tem a Versao B? ");
        if (scanf("%d", &n) != 1 || n <= 0) {
            limpar_buffer();
            liberar_linhas(linhasA, m);
            printf(ANSI_VERMELHO "  Quantidade invalida.\n" ANSI_RESET);
            return;
        }
        limpar_buffer();

        linhasB = (char **)malloc(n * sizeof(char *));
        printf("  Digite as %d linhas da Versao B:\n", n);
        for (int i = 0; i < n; i++) {
            printf("  " ANSI_CINZA "B[%d]: " ANSI_RESET, i + 1);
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

        printf("\n  Arquivo Versao A " ANSI_CINZA "[Enter = exemplos/versao_a.txt]" ANSI_RESET ": ");
        if (!fgets(caminhoA, sizeof(caminhoA), stdin)) return;
        caminhoA[strcspn(caminhoA, "\r\n")] = '\0';
        if (strlen(caminhoA) == 0) strcpy(caminhoA, "exemplos/versao_a.txt");

        printf("  Arquivo Versao B " ANSI_CINZA "[Enter = exemplos/versao_b.txt]" ANSI_RESET ": ");
        if (!fgets(caminhoB, sizeof(caminhoB), stdin)) return;
        caminhoB[strcspn(caminhoB, "\r\n")] = '\0';
        if (strlen(caminhoB) == 0) strcpy(caminhoB, "exemplos/versao_b.txt");

        linhasA = carregar_linhas_de_arquivo(caminhoA, &m);
        linhasB = carregar_linhas_de_arquivo(caminhoB, &n);

        if (!linhasA || !linhasB || m == 0 || n == 0) {
            printf(ANSI_VERMELHO "\n  Erro: Nao foi possivel abrir os arquivos ('%s' e '%s').\n" ANSI_RESET, caminhoA, caminhoB);
            if (linhasA) liberar_linhas(linhasA, m);
            if (linhasB) liberar_linhas(linhasB, n);
            pausar();
            return;
        }
        printf(ANSI_ROSA "\n  [OK] Arquivos carregados " ANSI_CINZA "(Versao A: %d linhas, Versao B: %d linhas)\n" ANSI_RESET, m, n);
    } else {
        printf(ANSI_VERMELHO "  Opcao invalida.\n" ANSI_RESET);
        return;
    }

    int ver_matriz = 1;
    printf("\n  Exibir matriz DP? " ANSI_CINZA "(1-Sim / 0-Nao)" ANSI_RESET ": ");
    if (scanf("%d", &ver_matriz) != 1) {
        ver_matriz = 1;
    }
    limpar_buffer();

    printf("\n");
    executar_diff(linhasA, m, linhasB, n, ver_matriz);

    liberar_linhas(linhasA, m);
    liberar_linhas(linhasB, n);
    pausar();
}

void fluxo_pipeline(void) {
    int opcao = 0;

    printf("\n  " ANSI_ROSA_FORTE ANSI_NEGRITO "AGENDAMENTO CI/CD (GULOSO)" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  " ANSI_ROSA "[1]" ANSI_RESET " Escrever no terminal\n");
    printf("  " ANSI_ROSA "[2]" ANSI_RESET " Carregar arquivo existente\n");
    printf("  " ANSI_CINZA "[0]" ANSI_RESET " Voltar ao menu principal\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  Opcao > ");

    if (scanf("%d", &opcao) != 1) {
        limpar_buffer();
        printf(ANSI_VERMELHO "  Opcao invalida!\n" ANSI_RESET);
        return;
    }
    limpar_buffer();

    if (opcao == 0) return;

    Pipeline *pipelines = NULL;
    int total = 0;

    if (opcao == 1) {
        printf("\n  Quantos pipelines deseja cadastrar? ");
        if (scanf("%d", &total) != 1 || total <= 0) {
            limpar_buffer();
            printf(ANSI_VERMELHO "  Quantidade invalida.\n" ANSI_RESET);
            return;
        }
        limpar_buffer();

        pipelines = (Pipeline *)malloc(total * sizeof(Pipeline));
        for (int i = 0; i < total; i++) {
            pipelines[i].id = i + 1;
            printf("\n  " ANSI_ROSA_CLARO "Pipeline #%d" ANSI_RESET "\n", i + 1);
            printf("  Nome do desenvolvedor / servico: ");
            if (!fgets(pipelines[i].dev, sizeof(pipelines[i].dev), stdin)) {
                strcpy(pipelines[i].dev, "Dev");
            }
            pipelines[i].dev[strcspn(pipelines[i].dev, "\r\n")] = '\0';

            char str_ini[10], str_fim[10];
            printf("  Horario de inicio (HH:MM): ");
            if (!fgets(str_ini, sizeof(str_ini), stdin)) strcpy(str_ini, "08:00");
            str_ini[strcspn(str_ini, "\r\n")] = '\0';

            printf("  Horario de termino (HH:MM): ");
            if (!fgets(str_fim, sizeof(str_fim), stdin)) strcpy(str_fim, "09:00");
            str_fim[strcspn(str_fim, "\r\n")] = '\0';

            pipelines[i].inicio = hhmm_para_minutos(str_ini);
            pipelines[i].fim = hhmm_para_minutos(str_fim);

            if (pipelines[i].fim <= pipelines[i].inicio) {
                printf(ANSI_ROSA_CLARO "  Aviso: Ajustando horario de fim para inicio + 30 min.\n" ANSI_RESET);
                pipelines[i].fim = pipelines[i].inicio + 30;
            }
        }
    } else if (opcao == 2) {
        char caminho[260];
        printf("\n  Arquivo de pipelines " ANSI_CINZA "[Enter = exemplos/pipelines.txt]" ANSI_RESET ": ");
        if (!fgets(caminho, sizeof(caminho), stdin)) return;
        caminho[strcspn(caminho, "\r\n")] = '\0';
        if (strlen(caminho) == 0) strcpy(caminho, "exemplos/pipelines.txt");

        pipelines = carregar_pipelines_de_arquivo(caminho, &total);
        if (!pipelines || total == 0) {
            printf(ANSI_VERMELHO "\n  Erro: Nao foi possivel abrir '%s' ou formato incorreto.\n" ANSI_RESET, caminho);
            printf(ANSI_CINZA "  Formato esperado: id;nome_dev;HH:MM;HH:MM\n" ANSI_RESET);
            if (pipelines) free(pipelines);
            pausar();
            return;
        }
        printf(ANSI_ROSA "\n  [OK] Arquivo carregado " ANSI_CINZA "(%d pipelines encontrados)\n" ANSI_RESET, total);
    } else {
        printf(ANSI_VERMELHO "  Opcao invalida.\n" ANSI_RESET);
        return;
    }

    int detalhado = 1;
    printf("\n  Exibir passo a passo da escolha gulosa? " ANSI_CINZA "(1-Sim / 0-Nao)" ANSI_RESET ": ");
    if (scanf("%d", &detalhado) != 1) {
        detalhado = 1;
    }
    limpar_buffer();

    printf("\n");
    executar_agendamento(pipelines, total, detalhado);
    free(pipelines);
    pausar();
}

void menu_principal(void) {
    int opcao = -1;

    do {
        printf("\n  " ANSI_ROSA_FORTE ANSI_NEGRITO "SISTEMA DE CONTROLE DE VERSAO & CI/CD" ANSI_RESET "\n");
        printf("  " ANSI_CINZA "──────────────────────────────────────────────────" ANSI_RESET "\n");
        printf("  " ANSI_ROSA "[1]" ANSI_RESET " Diff de Codigo " ANSI_CINZA "(Programacao Dinamica - LCS)" ANSI_RESET "\n");
        printf("  " ANSI_ROSA "[2]" ANSI_RESET " Agendamento CI/CD " ANSI_CINZA "(Algoritmo Guloso)" ANSI_RESET "\n");
        printf("  " ANSI_CINZA "[0]" ANSI_RESET " Sair\n");
        printf("  " ANSI_CINZA "──────────────────────────────────────────────────" ANSI_RESET "\n");
        printf("  Opcao > ");

        int res = scanf("%d", &opcao);
        if (res == EOF) break;
        if (res != 1) {
            limpar_buffer();
            printf(ANSI_VERMELHO "  Opcao invalida! Digite um numero.\n" ANSI_RESET);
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
                printf("\n  " ANSI_ROSA "Programa encerrado com sucesso.\n\n" ANSI_RESET);
                break;
            default:
                printf(ANSI_VERMELHO "  Opcao invalida.\n" ANSI_RESET);
                break;
        }
    } while (opcao != 0);
}
