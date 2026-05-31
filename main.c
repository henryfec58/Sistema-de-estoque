#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS 50
#define TAM_NOME 50
#define TAM_BUFFER 128

typedef struct {
    int codigo;
    char nome[TAM_NOME];
    float preco;
    int quantidade;
} Produto;

int lerInteiro(const char *mensagem);
float lerFloat(const char *mensagem);
void lerTexto(const char *mensagem, char *destino, int tamanho);
int encontrarProdutoPorCodigo(const Produto produtos[], int total, int codigo);
void cadastrarProduto(Produto produtos[], int *total);
void listarProdutos(const Produto produtos[], int total);
void buscarProduto(const Produto produtos[], int total);
void atualizarEstoque(Produto produtos[], int total);
void calcularTotalEstoque(const Produto produtos[], int total);

int main(void) {
    Produto produtos[MAX_PRODUTOS];
    int totalProdutos = 0;
    int opcao;

    do {
        printf("\n===== SISTEMA COMERCIAL =====\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Listar produtos cadastrados\n");
        printf("3 - Buscar produto por codigo\n");
        printf("4 - Atualizar estoque\n");
        printf("5 - Calcular valor total em estoque\n");
        printf("6 - Sair\n");

        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1:
                cadastrarProduto(produtos, &totalProdutos);
                break;
            case 2:
                listarProdutos(produtos, totalProdutos);
                break;
            case 3:
                buscarProduto(produtos, totalProdutos);
                break;
            case 4:
                atualizarEstoque(produtos, totalProdutos);
                break;
            case 5:
                calcularTotalEstoque(produtos, totalProdutos);
                break;
            case 6:
                printf("Encerrando o sistema...\n");
                break;
            default:
                printf("Opcao invalida. Digite um numero entre 1 e 6.\n");
                break;
        }
    } while (opcao != 6);

    return 0;
}

int lerInteiro(const char *mensagem) {
    char buffer[TAM_BUFFER];
    int valor;

    while (1) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }

        if (sscanf(buffer, "%d", &valor) == 1) {
            return valor;
        }

        printf("Entrada invalida. Digite um numero inteiro.\n");
    }
}

float lerFloat(const char *mensagem) {
    char buffer[TAM_BUFFER];
    float valor;

    while (1) {
        printf("%s", mensagem);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }

        if (sscanf(buffer, "%f", &valor) == 1) {
            return valor;
        }

        printf("Entrada invalida. Digite um numero com decimal se necessario.\n");
    }
}

void lerTexto(const char *mensagem, char *destino, int tamanho) {
    char buffer[TAM_BUFFER];

    printf("%s", mensagem);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        destino[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\r\n")] = '\0';
    strncpy(destino, buffer, tamanho - 1);
    destino[tamanho - 1] = '\0';
}

int encontrarProdutoPorCodigo(const Produto produtos[], int total, int codigo) {
    for (int i = 0; i < total; i++) {
        if (produtos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void cadastrarProduto(Produto produtos[], int *total) {
    if (*total >= MAX_PRODUTOS) {
        printf("Limite de produtos atingido!\n");
        return;
    }

    printf("\n--- Cadastro de Produto ---\n");

    int codigo = lerInteiro("Codigo: ");
    if (encontrarProdutoPorCodigo(produtos, *total, codigo) != -1) {
        printf("Ja existe um produto com esse codigo. Cadastro cancelado.\n");
        return;
    }

    produtos[*total].codigo = codigo;
    lerTexto("Nome: ", produtos[*total].nome, TAM_NOME);
    produtos[*total].preco = lerFloat("Preco: ");
    produtos[*total].quantidade = lerInteiro("Quantidade: ");

    (*total)++;
    printf("Produto cadastrado com sucesso!\n");
}

void listarProdutos(const Produto produtos[], int total) {
    if (total == 0) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    printf("\n--- LISTA DE PRODUTOS ---\n");

    for (int i = 0; i < total; i++) {
        printf("\nProduto %d\n", i + 1);
        printf("Codigo: %d\n", produtos[i].codigo);
        printf("Nome: %s\n", produtos[i].nome);
        printf("Preco: R$ %.2f\n", produtos[i].preco);
        printf("Quantidade: %d\n", produtos[i].quantidade);
        printf("Valor em Estoque: R$ %.2f\n", produtos[i].preco * produtos[i].quantidade);
    }
}

void buscarProduto(const Produto produtos[], int total) {
    if (total == 0) {
        printf("Nenhum produto cadastrado para buscar.\n");
        return;
    }

    int codigo = lerInteiro("Digite o codigo do produto: ");
    int indice = encontrarProdutoPorCodigo(produtos, total, codigo);

    if (indice == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }

    printf("\nProduto encontrado!\n");
    printf("Codigo: %d\n", produtos[indice].codigo);
    printf("Nome: %s\n", produtos[indice].nome);
    printf("Preco: R$ %.2f\n", produtos[indice].preco);
    printf("Quantidade: %d\n", produtos[indice].quantidade);
}

void atualizarEstoque(Produto produtos[], int total) {
    if (total == 0) {
        printf("Nenhum produto cadastrado para atualizar.\n");
        return;
    }

    int codigo = lerInteiro("Digite o codigo do produto: ");
    int indice = encontrarProdutoPorCodigo(produtos, total, codigo);

    if (indice == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }

    printf("Produto: %s\n", produtos[indice].nome);
    printf("Quantidade atual: %d\n", produtos[indice].quantidade);
    produtos[indice].quantidade = lerInteiro("Nova quantidade: ");
    printf("Estoque atualizado com sucesso!\n");
}

void calcularTotalEstoque(const Produto produtos[], int total) {
    if (total == 0) {
        printf("Nenhum produto cadastrado para calcular o estoque.\n");
        return;
    }

    float totalGeral = 0.0f;
    for (int i = 0; i < total; i++) {
        totalGeral += produtos[i].preco * produtos[i].quantidade;
    }

    printf("Valor total em estoque: R$ %.2f\n", totalGeral);
}
