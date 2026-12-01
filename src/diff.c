#include "../include/diff.h"
#include "../include/cores.h"

int** alocar_dp(int m, int n) {
    int **dp = (int **)malloc((m + 1) * sizeof(int *));
    if (!dp) exit(EXIT_FAILURE);

    for (int i = 0; i <= m; i++) {
        dp[i] = (int *)calloc((n + 1), sizeof(int));
        if (!dp[i]) {
            for (int k = 0; k < i; k++) free(dp[k]);
            free(dp);
            exit(EXIT_FAILURE);
        }
    }
    return dp;
}

void liberar_dp(int **dp, int m) {
    if (!dp) return;
    for (int i = 0; i <= m; i++) {
        free(dp[i]);
    }
    free(dp);
}

void calcular_lcs(char **linhasA, int m, char **linhasB, int n, int **dp) {
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (strcmp(linhasA[i - 1], linhasB[j - 1]) == 0) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                int cima = dp[i - 1][j];
                int esq = dp[i][j - 1];
                dp[i][j] = (cima >= esq) ? cima : esq;
            }
        }
    }
}

void exibir_matriz_dp(int **dp, int m, int n, char **linhasA, char **linhasB) {
    printf("  " ANSI_ROSA_FORTE ANSI_NEGRITO "MATRIZ DP (LCS)" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "        j: ");
    for (int j = 0; j <= n; j++) printf("%6d", j);
    printf("\n             ");
    printf("   [e]");
    for (int j = 1; j <= n; j++) printf("  [B%d]", j);
    printf("\n  ────────────────────────────────────────────────────────────" ANSI_RESET "\n");

    for (int i = 0; i <= m; i++) {
        if (i == 0) printf("  " ANSI_CINZA "i:0 [ e] │ " ANSI_RESET);
        else printf("  " ANSI_CINZA "i:%d [A%d] │ " ANSI_RESET, i, i);

        for (int j = 0; j <= n; j++) {
            if (i > 0 && j > 0 && dp[i][j] > dp[i - 1][j] && dp[i][j] > dp[i][j - 1] && strcmp(linhasA[i - 1], linhasB[j - 1]) == 0) {
                printf(ANSI_ROSA ANSI_NEGRITO "%5d*" ANSI_RESET, dp[i][j]);
            } else {
                printf("%6d", dp[i][j]);
            }
        }
        printf("\n");
    }
    printf("  " ANSI_CINZA "────────────────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  Comprimento da LCS: " ANSI_ROSA_CLARO ANSI_NEGRITO "%d" ANSI_RESET "\n\n", dp[m][n]);
}

static void backtrack_diff(int **dp, char **linhasA, int i, char **linhasB, int j) {
    if (i > 0 && j > 0 && strcmp(linhasA[i - 1], linhasB[j - 1]) == 0) {
        backtrack_diff(dp, linhasA, i - 1, linhasB, j - 1);
        printf("    %s\n", linhasA[i - 1]);
    } else if (j > 0 && (i == 0 || dp[i][j - 1] >= dp[i - 1][j])) {
        backtrack_diff(dp, linhasA, i, linhasB, j - 1);
        printf("  " ANSI_ROSA "+ %s" ANSI_RESET "\n", linhasB[j - 1]);
    } else if (i > 0 && (j == 0 || dp[i][j - 1] < dp[i - 1][j])) {
        backtrack_diff(dp, linhasA, i - 1, linhasB, j);
        printf("  " ANSI_VERMELHO "- %s" ANSI_RESET "\n", linhasA[i - 1]);
    }
}

void reconstruir_diff(int **dp, char **linhasA, int m, char **linhasB, int n) {
    printf("  " ANSI_ROSA_FORTE ANSI_NEGRITO "RESULTADO DO DIFF" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "Legenda: mantida  ·  " ANSI_VERMELHO "- removida" ANSI_CINZA "  ·  " ANSI_ROSA "+ adicionada" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "────────────────────────────────────────────────────────────" ANSI_RESET "\n");
    backtrack_diff(dp, linhasA, m, linhasB, n);
    printf("  " ANSI_CINZA "────────────────────────────────────────────────────────────" ANSI_RESET "\n");
}

void exibir_arquivo(const char *titulo, char **linhas, int total_linhas) {
    printf("  " ANSI_ROSA_FORTE ANSI_NEGRITO "%s" ANSI_RESET ANSI_CINZA " (%d linhas)" ANSI_RESET "\n", titulo, total_linhas);
    printf("  " ANSI_CINZA "────────────────────────────────────────────────────────────" ANSI_RESET "\n");
    for (int i = 0; i < total_linhas; i++) {
        printf("  " ANSI_CINZA "%3d │ " ANSI_RESET "%s\n", i + 1, linhas[i]);
    }
    printf("  " ANSI_CINZA "────────────────────────────────────────────────────────────" ANSI_RESET "\n\n");
}

void executar_diff(char **linhasA, int m, char **linhasB, int n, int exibir_dp_flag) {
    exibir_arquivo("Versao A", linhasA, m);
    exibir_arquivo("Versao B", linhasB, n);

    int **dp = alocar_dp(m, n);
    calcular_lcs(linhasA, m, linhasB, n, dp);

    if (exibir_dp_flag) {
        exibir_matriz_dp(dp, m, n, linhasA, linhasB);
    }

    reconstruir_diff(dp, linhasA, m, linhasB, n);
    liberar_dp(dp, m);
}

char** criar_vetor_linhas(const char *texto[], int total_linhas) {
    char **linhas = (char **)malloc(total_linhas * sizeof(char *));
    if (!linhas) exit(EXIT_FAILURE);

    for (int i = 0; i < total_linhas; i++) {
        size_t len = strlen(texto[i]);
        linhas[i] = (char *)malloc((len + 1) * sizeof(char));
        if (!linhas[i]) exit(EXIT_FAILURE);
        strcpy(linhas[i], texto[i]);
    }
    return linhas;
}

static FILE* abrir_arquivo_inteligente(const char *caminho) {
    if (!caminho || strlen(caminho) == 0) return NULL;

    char buffer[512];
    const char *p = caminho;
    while (*p == ' ' || *p == '"' || *p == '\'') p++;
    strncpy(buffer, p, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len - 1] == ' ' || buffer[len - 1] == '"' || buffer[len - 1] == '\'' || buffer[len - 1] == '\r' || buffer[len - 1] == '\n')) {
        buffer[--len] = '\0';
    }

    FILE *f = fopen(buffer, "r");
    if (f) return f;

    if (strncmp(buffer, "exemplo/", 8) == 0 || strncmp(buffer, "exemplo\\", 8) == 0) {
        char tentativa[600];
        snprintf(tentativa, sizeof(tentativa), "exemplos/%s", buffer + 8);
        f = fopen(tentativa, "r");
        if (f) return f;
    }

    if (strchr(buffer, '/') == NULL && strchr(buffer, '\\') == NULL) {
        char tentativa[600];
        snprintf(tentativa, sizeof(tentativa), "exemplos/%s", buffer);
        f = fopen(tentativa, "r");
        if (f) return f;
    }

    return NULL;
}

char** carregar_linhas_de_arquivo(const char *caminho, int *total_linhas) {
    FILE *f = abrir_arquivo_inteligente(caminho);
    if (!f) {
        *total_linhas = 0;
        return NULL;
    }

    int capacidade = 16, contador = 0;
    char **linhas = (char **)malloc(capacidade * sizeof(char *));
    if (!linhas) { fclose(f); return NULL; }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), f)) {
        size_t len = strlen(buffer);
        while (len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r')) {
            buffer[--len] = '\0';
        }

        if (contador >= capacidade) {
            capacidade *= 2;
            char **temp = (char **)realloc(linhas, capacidade * sizeof(char *));
            if (!temp) {
                liberar_linhas(linhas, contador);
                fclose(f);
                return NULL;
            }
            linhas = temp;
        }

        linhas[contador] = (char *)malloc((len + 1) * sizeof(char));
        strcpy(linhas[contador], buffer);
        contador++;
    }

    fclose(f);
    *total_linhas = contador;
    return linhas;
}

void liberar_linhas(char **linhas, int total_linhas) {
    if (!linhas) return;
    for (int i = 0; i < total_linhas; i++) {
        if (linhas[i]) free(linhas[i]);
    }
    free(linhas);
}
