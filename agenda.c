#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONTATOS 100

struct Contato {
    char nome[50];
    char telefone[20];
    char email[50];
};

int validarEmail(char email[]) {
    return (strchr(email, '@') != NULL && strchr(email, '.') != NULL);
}

int validarTelefone(char telefone[]) {
    for (int i = 0; telefone[i] != '\0'; i++) {
        if (!isdigit(telefone[i]) && telefone[i] != '\n') {
            return 0;
        }
    }
    return 1;
}

int duplicado(struct Contato contatos[], int total, char nome[], char telefone[], char email[]) {
    for (int i = 0; i < total; i++) {
        if (strcmp(nome, contatos[i].nome) == 0 && strcmp(email, contatos[i].email) == 0) {
            printf("\nContato duplicado! Mesmo nome e e-mail já cadastrados.\n");
            return 1;
        } else if (strcmp(email, contatos[i].email) == 0) {
            printf("\nEste e-mail já está cadastrado!\n");
            return 1;
        } else if (strcmp(telefone, contatos[i].telefone) == 0) {
            printf("\nEste telefone já está cadastrado!\n");
            return 1;
        }
    }
    return 0;
}

void adicionarContato(struct Contato contatos[], int *total) {
    if (*total >= MAX_CONTATOS) {
        printf("Limite máximo de contatos atingido!\n");
        return;
    }

    char nome[50], telefone[20], email[50];

    printf("Nome: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Telefone: ");
    fgets(telefone, sizeof(telefone), stdin);
    telefone[strcspn(telefone, "\n")] = '\0';

    printf("E-mail: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    if (!validarTelefone(telefone)) {
        printf("\nTelefone inválido! Use apenas números.\n");
    } else if (!validarEmail(email)) {
        printf("\nE-mail inválido! Deve conter '@' e '.'.\n");
    } else if (!duplicado(contatos, *total, nome, telefone, email)) {
        strcpy(contatos[*total].nome, nome);
        strcpy(contatos[*total].telefone, telefone);
        strcpy(contatos[*total].email, email);
        (*total)++;
        printf("\nContato cadastrado com sucesso!\n");
    }
}

void listarContatos(struct Contato contatos[], int total) {
    printf("\n=== Lista de Contatos ===\n");
    if (total == 0) {
        printf("Nenhum contato cadastrado.\n");
    } else {
        for (int i = 0; i < total; i++) {
            printf("%d. %s - %s - %s\n",
                   i + 1, contatos[i].nome, contatos[i].telefone, contatos[i].email);
        }
    }
}

void buscarContato(struct Contato contatos[], int total) {
    char busca[50];
    printf("Digite o nome do contato: ");
    fgets(busca, sizeof(busca), stdin);
    busca[strcspn(busca, "\n")] = '\0';

    int encontrado = 0;
    for (int i = 0; i < total; i++) {
        if (strcasecmp(busca, contatos[i].nome) == 0) {
            printf("Encontrado: %s - %s - %s\n",
                   contatos[i].nome, contatos[i].telefone, contatos[i].email);
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) {
        printf("Contato não encontrado.\n");
    }
}

void removerContato(struct Contato contatos[], int *total) {
    char nome[50];
    printf("Digite o nome do contato a remover: ");
    fgets(nome, 50, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    for (int i = 0; i < *total; i++) {
        if (strcasecmp(nome, contatos[i].nome) == 0) {
            for (int j = i; j < *total - 1; j++) {
                contatos[j] = contatos[j + 1];
            }
            (*total)--;
            printf("Contato removido com sucesso!\n");
            return;
        }
    }
    printf("Contato não encontrado.\n");
}

int main() {
    struct Contato contatos[MAX_CONTATOS];
    int total = 0;
    int opcao;

    while (1) {
        printf("\nAgenda de contatos: \n");
        printf("1 - Cadastrar contato\n");
        printf("2 - Listar contatos\n");
        printf("3 - Buscar contato\n");
        printf("4 - Remover contato\n");
        printf("5 - Sair\n");

        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1: adicionarContato(contatos, &total); break;
            case 2: listarContatos(contatos, total); break;
            case 3: buscarContato(contatos, total); break;
            case 4: removerContato(contatos, &total); break;
            case 5: printf("Você saiu!\n"); return 0;
            default: printf("Opção inválida! Tente novamente.\n");
        }
    }
}
