/*
 * Agenda telefônica: adiciona, exclui, pesquisa e lista contatos em memória.
 * Os textos na tela não têm acentos para funcionar em qualquer terminal.
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTATOS 1000
#define TAM_NOME 101
#define TAM_TELEFONE 21
#define TAM_EMAIL 51
#define TAM_LINHA 256

typedef struct {
    char nome[TAM_NOME];
    char telefone[TAM_TELEFONE];
    char email[TAM_EMAIL];
    char sexo;
    int idade;
    double peso;
    double altura;
} Contato;

/* Os contatos ocupam sempre as primeiras posições, sem espaços vazios. */
typedef struct {
    Contato contatos[MAX_CONTATOS];
    int total;
} Agenda;

/* Lê uma linha sem a quebra final. Corta a linha que não cabe. Encerra se a entrada acabar. */
static void ler_linha(const char *pergunta, char *texto, size_t tamanho) {
    printf("%s", pergunta);
    fflush(stdout);
    if (fgets(texto, (int)tamanho, stdin) == NULL) {
        printf("\n");
        exit(EXIT_SUCCESS);
    }
    if (strchr(texto, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    texto[strcspn(texto, "\r\n")] = '\0';
}

static void ler_texto(const char *pergunta, char *texto, size_t tamanho) {
    do {
        ler_linha(pergunta, texto, tamanho);
    } while (texto[0] == '\0');
}

/* Pergunta até receber um número entre min e max. */
static double ler_numero(const char *pergunta, double min, double max) {
    char linha[TAM_LINHA];
    for (;;) {
        char *fim;
        ler_linha(pergunta, linha, sizeof linha);
        double valor = strtod(linha, &fim);
        if (fim != linha && *fim == '\0' && valor >= min && valor <= max) {
            return valor;
        }
        printf("Digite um numero de %.0f a %.0f.\n", min, max);
    }
}

static int ler_inteiro(const char *pergunta, int min, int max) {
    for (;;) {
        double valor = ler_numero(pergunta, min, max);
        if (valor == floor(valor)) {
            return (int)valor;
        }
        printf("Digite um numero inteiro.\n");
    }
}

static int comparar_nomes(const void *a, const void *b) {
    return strcmp(((const Contato *)a)->nome, ((const Contato *)b)->nome);
}

/* Devolve a posição do contato, ou -1 se não existir. */
static int encontrar(const Agenda *agenda, const char *nome) {
    for (int i = 0; i < agenda->total; i++) {
        if (strcmp(agenda->contatos[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

static void mostrar(const Contato *contato) {
    printf("\n%s\n", contato->nome);
    printf("  Telefone: %s\n", contato->telefone);
    printf("  E-mail:   %s\n", contato->email);
    printf("  Sexo:     %c\n", contato->sexo);
    printf("  Idade:    %d\n", contato->idade);
    printf("  Peso:     %.2f kg\n", contato->peso);
    printf("  Altura:   %.2f m\n", contato->altura);
}

static void adicionar(Agenda *agenda) {
    if (agenda->total == MAX_CONTATOS) {
        printf("A agenda esta cheia.\n");
        return;
    }

    char sexo[TAM_LINHA];
    Contato *novo = &agenda->contatos[agenda->total];
    ler_texto("Nome: ", novo->nome, sizeof novo->nome);
    ler_texto("Telefone: ", novo->telefone, sizeof novo->telefone);
    ler_texto("E-mail: ", novo->email, sizeof novo->email);
    ler_texto("Sexo (uma letra): ", sexo, sizeof sexo);
    novo->sexo = sexo[0];
    novo->idade = ler_inteiro("Idade: ", 0, 150);
    novo->peso = ler_numero("Peso em kg: ", 0, 700);
    novo->altura = ler_numero("Altura em metros: ", 0, 3);

    agenda->total++;
    qsort(agenda->contatos, (size_t)agenda->total, sizeof *agenda->contatos, comparar_nomes);
    printf("Contato adicionado.\n");
}

static void excluir(Agenda *agenda) {
    char nome[TAM_NOME];
    ler_texto("Nome para excluir: ", nome, sizeof nome);

    int posicao = encontrar(agenda, nome);
    if (posicao < 0) {
        printf("Nome nao encontrado.\n");
        return;
    }

    agenda->total--;
    memmove(&agenda->contatos[posicao], &agenda->contatos[posicao + 1],
            (size_t)(agenda->total - posicao) * sizeof *agenda->contatos);
    printf("Contato excluido.\n");
}

static void pesquisar(const Agenda *agenda) {
    char nome[TAM_NOME];
    ler_texto("Nome para pesquisar: ", nome, sizeof nome);

    int posicao = encontrar(agenda, nome);
    if (posicao < 0) {
        printf("Nome nao encontrado.\n");
    } else {
        mostrar(&agenda->contatos[posicao]);
    }
}

static void listar(const Agenda *agenda) {
    if (agenda->total == 0) {
        printf("A agenda esta vazia.\n");
    }
    for (int i = 0; i < agenda->total; i++) {
        mostrar(&agenda->contatos[i]);
    }
}

int main(void) {
    static Agenda agenda;

    for (;;) {
        printf("\n--- AGENDA TELEFONICA ---\n"
               "1: Adicionar contato\n"
               "2: Excluir contato\n"
               "3: Pesquisar contato\n"
               "4: Listar contatos\n"
               "0: Sair\n");
        switch (ler_inteiro("Opcao: ", 0, 4)) {
            case 1: adicionar(&agenda); break;
            case 2: excluir(&agenda); break;
            case 3: pesquisar(&agenda); break;
            case 4: listar(&agenda); break;
            default: return EXIT_SUCCESS;
        }
    }
}
