#include "../include/pipeline.h"
#include "../include/cores.h"

void minutos_para_hhmm(int minutos, char *buffer, size_t tamanho) {
    if (!buffer || tamanho < 6) return;
    snprintf(buffer, tamanho, "%02d:%02d", minutos / 60, minutos % 60);
}

int hhmm_para_minutos(const char *str) {
    if (!str) return 0;
    int h = 0, m = 0;
    if (sscanf(str, "%d:%d", &h, &m) >= 1) {
        return h * 60 + m;
    }
    return 0;
}

int comparar_por_fim(const void *a, const void *b) {
    const Pipeline *p1 = (const Pipeline *)a;
    const Pipeline *p2 = (const Pipeline *)b;

    if (p1->fim != p2->fim) {
        return (p1->fim - p2->fim);
    }
    return (p1->inicio - p2->inicio);
}

int agendar_pipelines(Pipeline *pipelines, int total, Pipeline *selecionados, int *decisoes) {
    if (total <= 0) return 0;

    qsort(pipelines, total, sizeof(Pipeline), comparar_por_fim);

    int count = 0;
    selecionados[count++] = pipelines[0];
    if (decisoes) decisoes[0] = 1;

    int ultimo_fim = pipelines[0].fim;

    for (int i = 1; i < total; i++) {
        if (pipelines[i].inicio >= ultimo_fim) {
            selecionados[count++] = pipelines[i];
            ultimo_fim = pipelines[i].fim;
            if (decisoes) decisoes[i] = 1;
        } else {
            if (decisoes) decisoes[i] = 0;
        }
    }
    return count;
}

void exibir_tabela_pipelines(const char *titulo, const Pipeline *lista, int total) {
    printf("  " ANSI_ROSA_FORTE ANSI_NEGRITO "%s" ANSI_RESET ANSI_CINZA " (%d)" ANSI_RESET "\n", titulo, total);
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "ID   Desenvolvedor                    Inicio    Fim     Duracao" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n");

    for (int i = 0; i < total; i++) {
        char str_ini[6], str_fim[6];
        minutos_para_hhmm(lista[i].inicio, str_ini, sizeof(str_ini));
        minutos_para_hhmm(lista[i].fim, str_fim, sizeof(str_fim));

        printf("  " ANSI_CINZA "%02d" ANSI_RESET "   %-30s   %s     %s   %3d min\n",
               lista[i].id, lista[i].dev, str_ini, str_fim, lista[i].fim - lista[i].inicio);
    }
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n\n");
}

void exibir_passo_a_passo_guloso(const Pipeline *ordenados, int total, const int *decisoes) {
    printf("  " ANSI_ROSA_FORTE ANSI_NEGRITO "ESCOLHA GULOSA PASSO A PASSO" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n");

    int ultimo_fim = 0;
    for (int i = 0; i < total; i++) {
        char str_ini[6], str_fim[6];
        minutos_para_hhmm(ordenados[i].inicio, str_ini, sizeof(str_ini));
        minutos_para_hhmm(ordenados[i].fim, str_fim, sizeof(str_fim));

        if (i == 0) {
            printf("  " ANSI_CINZA "[P%02d]" ANSI_RESET " %-28s " ANSI_CINZA "%s-%s  ->  " ANSI_ROSA ANSI_NEGRITO "ACEITO   " ANSI_RESET ANSI_CINZA "  (termina mais cedo)" ANSI_RESET "\n",
                   ordenados[i].id, ordenados[i].dev, str_ini, str_fim);
            ultimo_fim = ordenados[i].fim;
        } else {
            char str_ultimo[6];
            minutos_para_hhmm(ultimo_fim, str_ultimo, sizeof(str_ultimo));
            if (decisoes[i] == 1) {
                printf("  " ANSI_CINZA "[P%02d]" ANSI_RESET " %-28s " ANSI_CINZA "%s-%s  ->  " ANSI_ROSA ANSI_NEGRITO "ACEITO   " ANSI_RESET ANSI_CINZA "  (%s >= %s)" ANSI_RESET "\n",
                       ordenados[i].id, ordenados[i].dev, str_ini, str_fim, str_ini, str_ultimo);
                ultimo_fim = ordenados[i].fim;
            } else {
                printf("  " ANSI_CINZA "[P%02d]" ANSI_RESET " %-28s " ANSI_CINZA "%s-%s  ->  " ANSI_VERMELHO "REJEITADO" ANSI_RESET ANSI_CINZA "  (%s < %s)" ANSI_RESET "\n",
                       ordenados[i].id, ordenados[i].dev, str_ini, str_fim, str_ini, str_ultimo);
            }
        }
    }
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n\n");
}

void exibir_cronograma_final(const Pipeline *selecionados, int total_selecionados) {
    printf("  " ANSI_ROSA_FORTE ANSI_NEGRITO "CRONOGRAMA FINAL NO RUNNER" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "ID   Desenvolvedor                    Inicio    Fim     Duracao" ANSI_RESET "\n");
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n");

    int total_min = 0;
    for (int i = 0; i < total_selecionados; i++) {
        char str_ini[6], str_fim[6];
        minutos_para_hhmm(selecionados[i].inicio, str_ini, sizeof(str_ini));
        minutos_para_hhmm(selecionados[i].fim, str_fim, sizeof(str_fim));
        total_min += (selecionados[i].fim - selecionados[i].inicio);

        printf("  " ANSI_ROSA "%02d" ANSI_RESET "   %-30s   %s     %s   %3d min\n",
               selecionados[i].id, selecionados[i].dev, str_ini, str_fim, selecionados[i].fim - selecionados[i].inicio);
    }
    printf("  " ANSI_CINZA "──────────────────────────────────────────────────────────────────" ANSI_RESET "\n");
    printf("  Agendados: " ANSI_ROSA_CLARO ANSI_NEGRITO "%d" ANSI_RESET ANSI_CINZA "  ·  " ANSI_RESET
           "Tempo total: " ANSI_ROSA_CLARO ANSI_NEGRITO "%dh%02dmin" ANSI_RESET "\n\n",
           total_selecionados, total_min / 60, total_min % 60);
}

void executar_agendamento(Pipeline *lista_original, int total, int modo_detalhado) {
    if (total <= 0) {
        printf("  Nenhum pipeline para agendar.\n");
        return;
    }

    Pipeline *copia = (Pipeline *)malloc(total * sizeof(Pipeline));
    Pipeline *selecionados = (Pipeline *)malloc(total * sizeof(Pipeline));
    int *decisoes = (int *)malloc(total * sizeof(int));

    if (!copia || !selecionados || !decisoes) {
        free(copia); free(selecionados); free(decisoes);
        return;
    }

    memcpy(copia, lista_original, total * sizeof(Pipeline));

    exibir_tabela_pipelines("Pipelines Recebidos", copia, total);

    int total_selecionados = agendar_pipelines(copia, total, selecionados, decisoes);

    if (modo_detalhado) {
        exibir_tabela_pipelines("Ordenados por Horario de Fim", copia, total);
        exibir_passo_a_passo_guloso(copia, total, decisoes);
    }

    exibir_cronograma_final(selecionados, total_selecionados);

    free(copia);
    free(selecionados);
    free(decisoes);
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

    // Caso o usuario digite "exemplo/" em vez de "exemplos/"
    if (strncmp(buffer, "exemplo/", 8) == 0 || strncmp(buffer, "exemplo\\", 8) == 0) {
        char tentativa[600];
        snprintf(tentativa, sizeof(tentativa), "exemplos/%s", buffer + 8);
        f = fopen(tentativa, "r");
        if (f) return f;
    }

    // Caso digite apenas o nome do arquivo sem a pasta exemplos/
    if (strchr(buffer, '/') == NULL && strchr(buffer, '\\') == NULL) {
        char tentativa[600];
        snprintf(tentativa, sizeof(tentativa), "exemplos/%s", buffer);
        f = fopen(tentativa, "r");
        if (f) return f;
    }

    return NULL;
}

Pipeline* carregar_pipelines_de_arquivo(const char *caminho, int *total) {
    FILE *f = abrir_arquivo_inteligente(caminho);
    if (!f) {
        *total = 0;
        return NULL;
    }

    int capacidade = 16, contador = 0;
    Pipeline *lista = (Pipeline *)malloc(capacidade * sizeof(Pipeline));
    if (!lista) { fclose(f); *total = 0; return NULL; }

    char linha[256];
    while (fgets(linha, sizeof(linha), f)) {
        if (linha[0] == '#' || linha[0] == '\n' || linha[0] == '\r') continue;

        int id = 0;
        char dev[50] = {0}, str_ini[10] = {0}, str_fim[10] = {0};

        if (sscanf(linha, "%d;%49[^;];%9[^;];%9[^\r\n]", &id, dev, str_ini, str_fim) == 4) {
            if (contador >= capacidade) {
                capacidade *= 2;
                Pipeline *temp = (Pipeline *)realloc(lista, capacidade * sizeof(Pipeline));
                if (!temp) {
                    free(lista); fclose(f); *total = 0; return NULL;
                }
                lista = temp;
            }

            lista[contador].id = id;
            strncpy(lista[contador].dev, dev, sizeof(lista[contador].dev) - 1);
            lista[contador].dev[sizeof(lista[contador].dev) - 1] = '\0';
            lista[contador].inicio = hhmm_para_minutos(str_ini);
            lista[contador].fim = hhmm_para_minutos(str_fim);
            contador++;
        }
    }

    fclose(f);
    *total = contador;
    return lista;
}
