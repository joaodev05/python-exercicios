/*
 * Avaliacao N2 - Sistema de Petshop em Linguagem C
 * Conteudos: repeticao, switch, strings, vetores e funcoes
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USUARIO_CORRETO "admin"
#define SENHA_CORRETA   "1234"
#define MAX_TENTATIVAS  3
#define TAM_TEXTO       60
#define MAX_ITENS       100
#define NOME_LOJA       "DRAGON BOLA"

/* ---------- Dados do atendimento ---------- */
char funcionario[TAM_TEXTO];

char nomeCliente[TAM_TEXTO];
char telefoneCliente[TAM_TEXTO];
int  clienteCadastrado = 0;

char nomePet[TAM_TEXTO];
char especiePet[TAM_TEXTO];
char racaPet[TAM_TEXTO];
int  portePet = 0;            /* 1 = pequeno, 2 = medio, 3 = grande */
int  petCadastrado = 0;

/* ---------- Vetores do comprovante ---------- */
char  descItens[MAX_ITENS][TAM_TEXTO];
int   qtdItens[MAX_ITENS];
float valorItens[MAX_ITENS];
int   totalItens = 0;

/* ---------- Vetores de produtos (3 categorias x 3 produtos) ---------- */
const char *nomesCategorias[3] = {"ALIMENTOS", "ACESSORIOS", "HIGIENE"};

const char *nomesProdutos[3][3] = {
    {"Racao cao 10kg", "Racao gato 3kg", "Petisco"},
    {"Coleira", "Guia", "Caminha"},
    {"Shampoo", "Tapete higienico", "Escova de pelos"}
};

float precosProdutos[3][3] = {
    {120.00f, 65.00f, 15.00f},
    {35.00f, 28.00f, 89.90f},
    {22.50f, 45.00f, 18.00f}
};

/* ---------- Funcoes auxiliares de entrada ---------- */
void lerTexto(const char *mensagem, char *destino, int tamanho) {
    printf("%s", mensagem);
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';
}

int lerInteiro(const char *mensagem) {
    char buffer[TAM_TEXTO];
    char *fim;
    long valor;

    printf("%s", mensagem);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return -1;
    }
    valor = strtol(buffer, &fim, 10);
    if (fim == buffer) {
        return -1; /* nao digitou numero */
    }
    return (int)valor;
}

void opcaoInvalida(void) {
    printf("\n>> Opcao invalida! Tente novamente.\n");
}

/* ---------- Etapa 1: Login ---------- */
int fazerLogin(void) {
    char usuario[TAM_TEXTO];
    char senha[TAM_TEXTO];
    int tentativas = 0;

    printf("================================\n");
    printf("   LOGIN - %s\n", NOME_LOJA);
    printf("================================\n");

    while (tentativas < MAX_TENTATIVAS) {
        lerTexto("Usuario: ", usuario, TAM_TEXTO);
        lerTexto("Senha: ", senha, TAM_TEXTO);

        if (strcmp(usuario, USUARIO_CORRETO) == 0 &&
            strcmp(senha, SENHA_CORRETA) == 0) {
            strcpy(funcionario, usuario);
            printf("\nLogin realizado com sucesso!\n");
            return 1;
        }

        tentativas++;
        printf("\n>> Usuario ou senha incorretos. Tentativa %d de %d.\n\n",
               tentativas, MAX_TENTATIVAS);
    }

    printf("Numero maximo de tentativas atingido. Encerrando o programa.\n");
    return 0;
}

/* ---------- Registro de itens no comprovante ---------- */
void registrarItem(const char *descricao, int quantidade, float valor) {
    if (totalItens >= MAX_ITENS) {
        printf("\n>> Limite de itens do atendimento atingido!\n");
        return;
    }
    strcpy(descItens[totalItens], descricao);
    qtdItens[totalItens] = quantidade;
    valorItens[totalItens] = valor;
    totalItens++;
}

/* ---------- Etapa 3: Cadastros ---------- */
void cadastrarCliente(void) {
    printf("\n--- Cadastrar cliente ---\n");
    lerTexto("Nome do cliente: ", nomeCliente, TAM_TEXTO);
    lerTexto("Telefone: ", telefoneCliente, TAM_TEXTO);
    clienteCadastrado = 1;
    petCadastrado = 0; /* novo cliente: pet precisa ser cadastrado de novo */
    printf("\nCliente cadastrado com sucesso!\n");
}

void cadastrarPet(void) {
    int opcao;

    if (!clienteCadastrado) {
        printf("\n>> Cadastre o cliente antes de cadastrar o pet!\n");
        return;
    }

    printf("\n--- Cadastrar pet ---\n");
    lerTexto("Nome do pet: ", nomePet, TAM_TEXTO);

    do {
        opcao = lerInteiro("Especie (1 - Cao, 2 - Gato): ");
        switch (opcao) {
            case 1: strcpy(especiePet, "Cao"); break;
            case 2: strcpy(especiePet, "Gato"); break;
            default: opcaoInvalida();
        }
    } while (opcao != 1 && opcao != 2);

    lerTexto("Raca: ", racaPet, TAM_TEXTO);

    do {
        opcao = lerInteiro("Porte (1 - Pequeno, 2 - Medio, 3 - Grande): ");
        if (opcao < 1 || opcao > 3) {
            opcaoInvalida();
        }
    } while (opcao < 1 || opcao > 3);
    portePet = opcao;

    petCadastrado = 1;
    printf("\nPet cadastrado com sucesso!\n");
}

void menuCadastros(void) {
    int opcao;

    do {
        printf("\n--------- CADASTROS ----------\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Cadastrar pet\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: cadastrarCliente(); break;
            case 2: cadastrarPet(); break;
            case 0: break;
            default: opcaoInvalida();
        }
    } while (opcao != 0);
}

/* ---------- Etapa 4: Servicos (cada um e uma funcao) ---------- */
const char *nomePorte(int porte) {
    switch (porte) {
        case 1:  return "Pequeno";
        case 2:  return "Medio";
        default: return "Grande";
    }
}

/* Recebe o porte do pet e retorna o valor do banho */
float servicoBanho(int porte) {
    switch (porte) {
        case 1:  return 40.00f;
        case 2:  return 60.00f;
        case 3:  return 80.00f;
        default: return 0.0f;
    }
}

/* Recebe o tipo de tosa e retorna o valor */
float servicoTosa(int tipo) {
    switch (tipo) {
        case 1:  return 35.00f;   /* higienica */
        case 2:  return 70.00f;   /* completa */
        case 3:  return 90.00f;   /* na tesoura */
        default: return 0.0f;
    }
}

/* Recebe o tipo de servico veterinario e retorna o valor */
float servicoVeterinaria(int tipo) {
    switch (tipo) {
        case 1:  return 120.00f;  /* consulta */
        case 2:  return 90.00f;   /* vacina */
        case 3:  return 150.00f;  /* exame */
        default: return 0.0f;
    }
}

void atenderBanho(void) {
    char descricao[TAM_TEXTO];
    float valor = servicoBanho(portePet);

    sprintf(descricao, "Banho (porte %s)", nomePorte(portePet));
    registrarItem(descricao, 1, valor);
    printf("\nBanho registrado: R$ %.2f\n", valor);
}

void atenderTosa(void) {
    int opcao;
    float valor;
    const char *tipo = "";

    do {
        printf("\n--- Tipo de tosa ---\n");
        printf("1 - Higienica\n");
        printf("2 - Completa\n");
        printf("3 - Na tesoura\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: tipo = "Tosa higienica"; break;
            case 2: tipo = "Tosa completa"; break;
            case 3: tipo = "Tosa na tesoura"; break;
            case 0: break;
            default: opcaoInvalida();
        }

        if (opcao >= 1 && opcao <= 3) {
            valor = servicoTosa(opcao);
            registrarItem(tipo, 1, valor);
            printf("\n%s registrada: R$ %.2f\n", tipo, valor);
        }
    } while (opcao != 0 && !(opcao >= 1 && opcao <= 3));
}

void atenderVeterinaria(void) {
    int opcao;
    float valor;
    const char *tipo = "";

    do {
        printf("\n--- Veterinaria ---\n");
        printf("1 - Consulta\n");
        printf("2 - Vacina\n");
        printf("3 - Exame\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: tipo = "Veterinaria - Consulta"; break;
            case 2: tipo = "Veterinaria - Vacina"; break;
            case 3: tipo = "Veterinaria - Exame"; break;
            case 0: break;
            default: opcaoInvalida();
        }

        if (opcao >= 1 && opcao <= 3) {
            valor = servicoVeterinaria(opcao);
            registrarItem(tipo, 1, valor);
            printf("\n%s registrado: R$ %.2f\n", tipo, valor);
        }
    } while (opcao != 0 && !(opcao >= 1 && opcao <= 3));
}

void menuServicos(void) {
    int opcao;

    if (!clienteCadastrado || !petCadastrado) {
        printf("\n>> Cadastre o cliente e o pet antes de registrar servicos!\n");
        return;
    }

    do {
        printf("\n---------- SERVICOS ----------\n");
        printf("1 - Banho\n");
        printf("2 - Tosa\n");
        printf("3 - Veterinaria\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: atenderBanho(); break;
            case 2: atenderTosa(); break;
            case 3: atenderVeterinaria(); break;
            case 0: break;
            default: opcaoInvalida();
        }
    } while (opcao != 0);
}

/* ---------- Etapa 5: Produtos (vetores) ---------- */
void menuCategoria(int categoria) {
    int opcao, quantidade, i;
    float valor;

    do {
        printf("\n--------- %s ----------\n", nomesCategorias[categoria]);
        for (i = 0; i < 3; i++) {
            printf("%d - %-18s R$ %7.2f\n", i + 1,
                   nomesProdutos[categoria][i], precosProdutos[categoria][i]);
        }
        printf("0 - Voltar\n");
        opcao = lerInteiro("Produto: ");

        if (opcao >= 1 && opcao <= 3) {
            quantidade = lerInteiro("Quantidade: ");
            if (quantidade <= 0) {
                printf("\n>> Quantidade invalida!\n");
            } else {
                valor = precosProdutos[categoria][opcao - 1] * quantidade;
                registrarItem(nomesProdutos[categoria][opcao - 1],
                              quantidade, valor);
                printf("\nAdicionado: %d x %s = R$ %.2f\n", quantidade,
                       nomesProdutos[categoria][opcao - 1], valor);
            }
        } else if (opcao != 0) {
            opcaoInvalida();
        }
    } while (opcao != 0);
}

void menuProdutos(void) {
    int opcao;

    do {
        printf("\n---------- PRODUTOS ----------\n");
        printf("1 - Alimentos\n");
        printf("2 - Acessorios\n");
        printf("3 - Higiene\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: menuCategoria(0); break;
            case 2: menuCategoria(1); break;
            case 3: menuCategoria(2); break;
            case 0: break;
            default: opcaoInvalida();
        }
    } while (opcao != 0);
}

/* ---------- Etapa 6: Comprovante final ---------- */
void imprimirComprovante(void) {
    int i;
    float total = 0.0f;

    printf("\n==================================\n");
    printf("      COMPROVANTE DE ATENDIMENTO\n");
    printf("      %s\n", NOME_LOJA);
    printf("==================================\n");
    printf("Funcionario: %s\n", funcionario);

    if (clienteCadastrado) {
        printf("Cliente    : %s (Tel: %s)\n", nomeCliente, telefoneCliente);
    } else {
        printf("Cliente    : (nao cadastrado)\n");
    }

    if (petCadastrado) {
        printf("Pet        : %s - %s, %s, porte %s\n", nomePet, especiePet,
               racaPet, nomePorte(portePet));
    } else {
        printf("Pet        : (nao cadastrado)\n");
    }

    printf("----------------------------------\n");
    printf("%-28s %4s %10s\n", "Descricao", "Qtd", "Valor");
    printf("----------------------------------\n");

    if (totalItens == 0) {
        printf("Nenhum item registrado.\n");
    }

    for (i = 0; i < totalItens; i++) {
        printf("%-28s %4d %10.2f\n", descItens[i], qtdItens[i], valorItens[i]);
        total += valorItens[i];
    }

    printf("----------------------------------\n");
    printf("TOTAL DO ATENDIMENTO: R$ %.2f\n", total);
    printf("==================================\n");
}

/* ---------- Etapa 2: Menu principal ---------- */
void menuPrincipal(void) {
    int opcao;

    do {
        printf("\n================================\n");
        printf("   %s\n", NOME_LOJA);
        printf("================================\n");
        printf("1 - Cadastros\n");
        printf("2 - Servicos\n");
        printf("3 - Produtos\n");
        printf("4 - Comprovante final\n");
        printf("0 - Sair\n");
        printf("================================\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: menuCadastros(); break;
            case 2: menuServicos(); break;
            case 3: menuProdutos(); break;
            case 4: imprimirComprovante(); break;
            case 0: printf("\nEncerrando o sistema. Ate logo!\n"); break;
            default: opcaoInvalida();
        }
    } while (opcao != 0);
}

int main(void) {
    if (!fazerLogin()) {
        return 0;
    }
    menuPrincipal();
    return 0;
}
