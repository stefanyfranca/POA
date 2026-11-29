#ifndef DIFF_H
#define DIFF_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int** alocar_dp(int m, int n);
void liberar_dp(int **dp, int m);
void calcular_lcs(char **linhasA, int m, char **linhasB, int n, int **dp);
void exibir_matriz_dp(int **dp, int m, int n, char **linhasA, char **linhasB);
void reconstruir_diff(int **dp, char **linhasA, int m, char **linhasB, int n);
void executar_diff(char **linhasA, int m, char **linhasB, int n, int exibir_dp_flag);

char** carregar_linhas_de_arquivo(const char *caminho, int *total_linhas);
char** criar_vetor_linhas(const char *texto[], int total_linhas);
void liberar_linhas(char **linhas, int total_linhas);
void exibir_arquivo(const char *titulo, char **linhas, int total_linhas);

#endif
