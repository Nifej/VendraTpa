#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TAM 100

// Estrutura para armazenar dados do aluno
typedef struct Aluno {
    char matricula[20];
    char cpf[20];
    char nome[50];
    float nota;
    int idade;
    char curso[50];
    char cidade[50];
    struct Aluno* anterior;
    struct Aluno* proximo;
} Aluno;

// Criar novo aluno
Aluno* criarAluno(char* matricula, char* cpf, char* nome,
                  float nota, int idade, char* curso, char* cidade) {
    Aluno* novo = (Aluno*)malloc(sizeof(Aluno));
    strcpy(novo->matricula, matricula);
    strcpy(novo->cpf, cpf);
    strcpy(novo->nome, nome);
    novo->nota = nota;
    novo->idade = idade;
    strcpy(novo->curso, curso);
    strcpy(novo->cidade, cidade);
    novo->anterior = NULL;
    novo->proximo = NULL;
    return novo;
}

// Verifica CPF repetido
int cpfRepetido(Aluno* inicio, const char* cpf) {
    while (inicio != NULL) {
        if (strcmp(inicio->cpf, cpf) == 0)
            return 1;
        inicio = inicio->proximo;
    }
    return 0;
}

// Inserir de forma ordenada pelo nome
void inserirOrdenado(Aluno** inicio, Aluno* novo) {
    if (*inicio == NULL) {
        *inicio = novo;
        return;
    }
    Aluno* atual = *inicio;
    Aluno* anterior = NULL;
    while (atual != NULL && strcmp(atual->nome, novo->nome) < 0) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (anterior == NULL) { // inserir no início
        novo->proximo = *inicio;
        (*inicio)->anterior = novo;
        *inicio = novo;
    } else {
        novo->proximo = atual;
        novo->anterior = anterior;
        anterior->proximo = novo;
        if (atual != NULL)
            atual->anterior = novo;
    }
}

// Listar todos alunos
void listarAlunos(Aluno* vetor[]) {
    for (int i = 0; i < TAM; i++) {
        Aluno* temp = vetor[i];
        while (temp != NULL) {
            printf("[%d] %s | %s | %s | Nota: %.2f | Idade: %d | Curso: %s | Cidade: %s\n",
                   i, temp->matricula, temp->cpf, temp->nome,
                   temp->nota, temp->idade, temp->curso, temp->cidade);
            temp = temp->proximo;
        }
    }
}

// Carregar CSV com hashing pelos dois últimos dígitos do CPF
void carregarCSV(const char* nomeArquivo, Aluno* vetor[]) {
    FILE* arquivo = fopen(nomeArquivo, "r");
    if (!arquivo) {
        printf("Erro ao abrir o arquivo.\n");
        return;
    }

    char linha[256];
    fgets(linha, sizeof(linha), arquivo); // ignora cabeçalho

    while (fgets(linha, sizeof(linha), arquivo)) {
        char matricula[20], cpf[20], nome[50], notaStr[20], idadeStr[10], curso[50], cidade[50];

        char* token = strtok(linha, ",");
        strcpy(matricula, token);

        token = strtok(NULL, ",");
        strcpy(cpf, token);

        token = strtok(NULL, ",");
        strcpy(nome, token);

        token = strtok(NULL, ",");
        strcpy(notaStr, token);

        token = strtok(NULL, ",");
        strcpy(idadeStr, token);

        token = strtok(NULL, ",");
        strcpy(curso, token);

        token = strtok(NULL, ",\n");
        strcpy(cidade, token);

        float nota = atof(notaStr);
        int idade = atoi(idadeStr);

        // Calcula índice usando os dois últimos dígitos do CPF
        int tamCPF = strlen(cpf);
        int ultimos2 = atoi(&cpf[tamCPF - 2]);
        int indice = ultimos2 % TAM;

        // Verifica CPF repetido no índice
        if (!cpfRepetido(vetor[indice], cpf)) {
            inserirOrdenado(&vetor[indice], criarAluno(matricula, cpf, nome, nota, idade, curso, cidade));
        } else {
            printf("?? CPF repetido: %s (ignorado)\n", cpf);
        }
    }
    fclose(arquivo);
}

int main() {
    Aluno* tabela[TAM] = {NULL};

    clock_t inicio, fim;
    double tempo;

    inicio = clock();
    carregarCSV("alunos_completos.csv", tabela);
    fim = clock();

    tempo = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    printf("\n--- LISTA DE ALUNOS ---\n");
    listarAlunos(tabela);

    printf("\nTempo de execução: %.6f segundos\n", tempo);

    // Comentário com tempo medido (pode variar)
    // Tempo gasto: ~0.003200 segundos

    return 0;
}
