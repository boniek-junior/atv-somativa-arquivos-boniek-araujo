#include <stdio.h>
#include <stdlib.h>

struct Cliente {
    int numeroConta;
    char nome[50];
    float saldo;
};

void cadastrarCliente(FILE *arquivo) {
    struct Cliente cliente;
    int posicao;
    
    printf("Digite a posicao (1 a 100): ");
    scanf("%d", &posicao);
    
    fseek(arquivo, (posicao - 1) * sizeof(struct Cliente), SEEK_SET);
    fread(&cliente, sizeof(struct Cliente), 1, arquivo);
    
    if (cliente.numeroConta != 0) {
        printf("Esta posicao ja esta ocupada.\n");
    } else {
        printf("Numero da conta: ");
        scanf("%d", &cliente.numeroConta);
        printf("Nome: ");
        scanf(" %[^\n]s", cliente.nome);
        printf("Saldo inicial: ");
        scanf("%f", &cliente.saldo);
        
        fseek(arquivo, (posicao - 1) * sizeof(struct Cliente), SEEK_SET);
        fwrite(&cliente, sizeof(struct Cliente), 1, arquivo);
        printf("Cliente cadastrado com sucesso.\n");
    }
}

void consultarCliente(FILE *arquivo) {
    struct Cliente cliente;
    int numero, achou = 0;
    
    printf("Digite o numero da conta: ");
    scanf("%d", &numero);
    
    rewind(arquivo);
    while (fread(&cliente, sizeof(struct Cliente), 1, arquivo) == 1) {
        if (cliente.numeroConta == numero) {
            printf("Conta: %d\nNome: %s\nSaldo: R$ %.2f\n", cliente.numeroConta, cliente.nome, cliente.saldo);
            achou = 1;
            break;
        }
    }
    if (achou == 0) {
        printf("Cliente nao encontrado.\n");
    }
}

void atualizarSaldo(FILE *arquivo) {
    struct Cliente cliente;
    int numero, achou = 0;
    float valor;
    long posAtual = 0;
    
    printf("Digite o numero da conta: ");
    scanf("%d", &numero);
    
    rewind(arquivo);
    while (fread(&cliente, sizeof(struct Cliente), 1, arquivo) == 1) {
        if (cliente.numeroConta == numero) {
            printf("Saldo atual: R$ %.2f\n", cliente.saldo);
            printf("Digite o valor para atualizar (use negativo para sacar): ");
            scanf("%f", &valor);
            cliente.saldo += valor;
            
            fseek(arquivo, posAtual * sizeof(struct Cliente), SEEK_SET);
            fwrite(&cliente, sizeof(struct Cliente), 1, arquivo);
            printf("Saldo atualizado com sucesso.\n");
            achou = 1;
            break;
        }
        posAtual++;
    }
    if (achou == 0) {
        printf("Cliente nao encontrado.\n");
    }
}

void encerrarConta(FILE *arquivo) {
    struct Cliente cliente;
    struct Cliente clienteVazio = {0, "", 0.0};
    int numero, achou = 0;
    long posExcluir = 0;
    
    printf("Digite o numero da conta para encerrar: ");
    scanf("%d", &numero);
    
    rewind(arquivo);
    while (fread(&cliente, sizeof(struct Cliente), 1, arquivo) == 1) {
        if (cliente.numeroConta == numero) {
            fseek(arquivo, posExcluir * sizeof(struct Cliente), SEEK_SET);
            fwrite(&clienteVazio, sizeof(struct Cliente), 1, arquivo);
            printf("Conta encerrada.\n");
            achou = 1;
            break;
        }
        posExcluir++;
    }
    if (achou == 0) {
        printf("Cliente nao encontrado.\n");
    }
}

void listarClientes(FILE *arquivo) {
    struct Cliente cliente;
    
    rewind(arquivo);
    printf("\n--- Lista de Clientes ---\n");
    while (fread(&cliente, sizeof(struct Cliente), 1, arquivo) == 1) {
        if (cliente.numeroConta != 0) {
            printf("Conta: %d - Nome: %s - Saldo: R$ %.2f\n", cliente.numeroConta, cliente.nome, cliente.saldo);
        }
    }
}

void repetirListagem(FILE *arquivo) {
    printf("\n--- Repetindo a Lista de Clientes ---\n");
    listarClientes(arquivo);
}

int main() {
    FILE *arquivo;
    struct Cliente clienteVazio = {0, "", 0.0};
    int opcao;

    arquivo = fopen("contas.dat", "rb+");
    if (arquivo == NULL) {
        arquivo = fopen("contas.dat", "wb+");
        for (int i = 0; i < 100; i++) {
            fwrite(&clienteVazio, sizeof(struct Cliente), 1, arquivo);
        }
    }

    do {
        printf("\n--- MENU ---\n");
        printf("1. Cadastrar um novo cliente em uma posicao especifica.\n");
        printf("2. Consulte um cliente pelo numero da conta.\n");
        printf("3. Atualizar o saldo de um cliente.\n");
        printf("4. Encerra conta (retirar cliente).\n");
        printf("5. Listar todos os clientes.\n");
        printf("6. Restaurar a leitura do arquivo do inicio com rewind() para repetir a listagem.\n");
        printf("7. Encerrar.\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarCliente(arquivo);
                break;
            case 2:
                consultarCliente(arquivo);
                break;
            case 3:
                atualizarSaldo(arquivo);
                break;
            case 4:
                encerrarConta(arquivo);
                break;
            case 5:
                listarClientes(arquivo);
                break;
            case 6:
                repetirListagem(arquivo);
                break;
            case 7:
                printf("Programa encerrado.\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 7);

    fclose(arquivo);
    return 0;
}
