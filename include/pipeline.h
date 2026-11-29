#ifndef PIPELINE_H
#define PIPELINE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char dev[50];
    int inicio; // Minutos desde 00:00
    int fim;    // Minutos desde 00:00
} Pipeline;

void minutos_para_hhmm(int minutos, char *buffer, size_t tamanho);
int hhmm_para_minutos(const char *str);
int comparar_por_fim(const void *a, const void *b);
int agendar_pipelines(Pipeline *pipelines, int total, Pipeline *selecionados, int *decisoes);

void exibir_tabela_pipelines(const char *titulo, const Pipeline *lista, int total);
void exibir_cronograma_final(const Pipeline *selecionados, int total_selecionados);
void exibir_passo_a_passo_guloso(const Pipeline *ordenados, int total, const int *decisoes);
void executar_agendamento(Pipeline *lista_original, int total, int modo_detalhado);

Pipeline* carregar_pipelines_de_arquivo(const char *caminho, int *total);

#endif
