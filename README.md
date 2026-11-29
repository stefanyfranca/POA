# Plataforma de Controle de Versão & CI/CD Engine
**Trabalho Final da Disciplina de Projeto e Otimização de Algoritmos (POA)**  
**Linguagem:** C (C99)  

---

## 1. Estrutura do Projeto

```
POA/
├── bin/
│   └── vcs_engine.exe           # Executavel compilado
├── include/
│   ├── diff.h                   # Cabecalho do Diff (LCS)
│   ├── pipeline.h               # Cabecalho do Agendador CI/CD (Guloso)
│   └── menu.h                   # Cabecalho do Menu e Terminal
├── src/
│   ├── diff.c                   # Matriz DP, calculo LCS e Backtracking
│   ├── pipeline.c               # qsort e selecao gulosa de atividades
│   ├── menu.c                   # Interface enxuta de terminal
│   └── main.c                   # Entry point simples
├── exemplos/
│   ├── versao_a.txt             # Versao A de exemplo
│   ├── versao_b.txt             # Versao B de exemplo
│   └── pipelines.txt            # Pipelines de exemplo (id;dev;inicio;fim)
├── build.bat                    # Script batch para compilar no Windows
├── Makefile                     # Script Make para compilar
└── README.md                    # Documentacao
```

---

## 2. Como Compilar e Rodar

### No Windows:
Basta executar o script [build.bat](file:///C:/Users/stefa/OneDrive/Desktop/POA/build.bat) ou compilar direto:
```powershell
gcc -Wall -Wextra -pedantic -std=c99 -Iinclude src/main.c src/diff.c src/pipeline.c src/menu.c -o bin/vcs_engine.exe
.\bin\vcs_engine.exe
```

---

## 3. Fluxo de Navegação

O menu principal possui apenas 2 ferramentas:
1. **Diff de Codigo (Programacao Dinamica - LCS)**
2. **Agendamento CI/CD (Algoritmo Guloso)**
0. **Sair**

Dentro de cada ferramenta, há **apenas 2 opções de entrada**:
- **Opção 1:** Escrever diretamente no terminal
- **Opção 2:** Carregar de um arquivo existente `.txt` (aperte Enter para usar os arquivos da pasta `exemplos/`)
