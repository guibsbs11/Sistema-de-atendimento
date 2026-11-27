#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int idade;
    char genero;
    int gestante;
    int lactante;
    int especial;
    int obeso;
    char senha[10];
    char categoria[20];
} Paciente;

Paciente pacientes[MAX];

int total = 0;

int contN = 0;
int contP = 0;
int contU = 0;

int filaN[MAX], filaP[MAX], filaU[MAX];
int qtdN = 0, qtdP = 0, qtdU = 0;

int atual = -1;

// Leitura e validacao de numeros
int lerNumero(char mensagem[], int minimo, int maximo) {
    int valor;

    while (1) {
        printf("%s", mensagem);

        if (scanf("%d", &valor) != 1) {
            printf("Entrada invalida! Digite um numero.\n");

            while (getchar() != '\n');
        }
        else if (valor < minimo || valor > maximo) {
            printf("Valor invalido! Digite entre %d e %d.\n",
                   minimo, maximo);
        }
        else {
            return valor;
        }
    }
}

// Classifica o paciente
int classificarPaciente(Paciente p) {

    if (p.idade > 80) {
        return 3;
    }

    if (p.gestante == 1 || p.lactante == 1 ||
        p.especial == 1 || p.obeso == 1) {
        return 2;
    }

    if (p.genero == 'F' && p.idade >= 60) {
        return 2;
    }

    if (p.genero == 'M' && p.idade >= 65) {
        return 2;
    }

    return 1;
}

// Gera a senha do paciente
void gerarSenha(int posicao, int tipo) {

    if (tipo == 3) {
        contU++;
        sprintf(pacientes[posicao].senha, "U%03d", contU);
        strcpy(pacientes[posicao].categoria, "Urgente");

        filaU[qtdU] = posicao;
        qtdU++;
    }
    else if (tipo == 2) {
        contP++;
        sprintf(pacientes[posicao].senha, "P%03d", contP);
        strcpy(pacientes[posicao].categoria, "Preferencial");

        filaP[qtdP] = posicao;
        qtdP++;
    }
    else {
        contN++;
        sprintf(pacientes[posicao].senha, "N%03d", contN);
        strcpy(pacientes[posicao].categoria, "Normal");

        filaN[qtdN] = posicao;
        qtdN++;
    }
}

// Cadastra um paciente
void cadastrarPaciente() {

    if (total >= MAX) {
        printf("\nLimite de pacientes atingido!\n");
        return;
    }

    printf("\n--- CADASTRO DE PACIENTE ---\n");

    printf("Genero (F/M): ");
    scanf(" %c", &pacientes[total].genero);

    if (pacientes[total].genero >= 'a' &&
        pacientes[total].genero <= 'z') {
        pacientes[total].genero -= 32;
    }

    if (pacientes[total].genero != 'F' &&
        pacientes[total].genero != 'M') {
        printf("Genero invalido!\n");
        return;
    }

    pacientes[total].idade = lerNumero(
        "Idade: ", 0, 120
    );

    pacientes[total].gestante = 0;
    pacientes[total].lactante = 0;

    if (pacientes[total].genero == 'F') {

        pacientes[total].gestante = lerNumero(
            "Gestante? (1-Sim / 0-Nao): ", 0, 1
        );

        pacientes[total].lactante = lerNumero(
            "Lactante? (1-Sim / 0-Nao): ", 0, 1
        );
    }

    pacientes[total].especial = lerNumero(
        "Possui necessidade especial? (1-Sim / 0-Nao): ", 0, 1
    );

    pacientes[total].obeso = lerNumero(
        "Possui obesidade? (1-Sim / 0-Nao): ", 0, 1
    );

    int tipo = classificarPaciente(pacientes[total]);

    gerarSenha(total, tipo);

    printf("\nPaciente cadastrado com sucesso!\n");
    printf("Senha: %s\n", pacientes[total].senha);
    printf("Categoria: %s\n", pacientes[total].categoria);

    total++;
}

// Consulta a proxima senha
void consultarProxima() {

    if (qtdU > 0) {
        printf("\nProxima senha: %s\n",
               pacientes[filaU[0]].senha);
    }
    else if (qtdP > 0) {
        printf("\nProxima senha: %s\n",
               pacientes[filaP[0]].senha);
    }
    else if (qtdN > 0) {
        printf("\nProxima senha: %s\n",
               pacientes[filaN[0]].senha);
    }
    else {
        printf("\nNao existem pacientes na fila.\n");
    }
}

// Chama o proximo paciente
void chamarPaciente() {

    if (atual != -1) {
        printf("\nFinalize o atendimento atual primeiro!\n");
        return;
    }

    int posicao = -1;

    if (qtdU > 0) {

        posicao = filaU[0];

        for (int i = 0; i < qtdU - 1; i++) {
            filaU[i] = filaU[i + 1];
        }

        qtdU--;
    }
    else if (qtdP > 0) {

        posicao = filaP[0];

        for (int i = 0; i < qtdP - 1; i++) {
            filaP[i] = filaP[i + 1];
        }

        qtdP--;
    }
    else if (qtdN > 0) {

        posicao = filaN[0];

        for (int i = 0; i < qtdN - 1; i++) {
            filaN[i] = filaN[i + 1];
        }

        qtdN--;
    }

    if (posicao == -1) {
        printf("\nNao existem pacientes aguardando.\n");
        return;
    }

    atual = posicao;

    printf("\n========== CHAMADA ==========\n");
    printf("Senha chamada: %s\n", pacientes[atual].senha);
    printf("Categoria: %s\n", pacientes[atual].categoria);
}

// Finaliza o atendimento
void finalizarAtendimento() {

    if (atual == -1) {
        printf("\nNao existe atendimento em andamento.\n");
        return;
    }

    printf("\nAtendimento da senha %s finalizado!\n",
           pacientes[atual].senha);

    atual = -1;
}

// Mostra o painel
void mostrarPainel() {

    printf("\n========== PAINEL DA CLINICA ==========\n");

    if (atual == -1) {
        printf("Senha atual: Nenhuma\n");
    }
    else {
        printf("Senha atual: %s\n", pacientes[atual].senha);
        printf("Categoria: %s\n", pacientes[atual].categoria);
    }

    printf("\n--- PROXIMAS SENHAS ---\n");

    for (int i = 0; i < qtdU; i++) {
        printf("%s - Urgente\n", pacientes[filaU[i]].senha);
    }

    for (int i = 0; i < qtdP; i++) {
        printf("%s - Preferencial\n", pacientes[filaP[i]].senha);
    }

    for (int i = 0; i < qtdN; i++) {
        printf("%s - Normal\n", pacientes[filaN[i]].senha);
    }

    printf("\n--- QUANTIDADE EM ESPERA ---\n");

    printf("Urgentes: %d\n", qtdU);
    printf("Preferenciais: %d\n", qtdP);
    printf("Normais: %d\n", qtdN);

    printf("Total: %d\n", qtdU + qtdP + qtdN);
}

// Menu principal
int main() {

    int opcao;

    do {
        printf("\n===== SISTEMA DA CLINICA =====\n");
        printf("1 - Cadastrar paciente\n");
        printf("2 - Consultar proxima senha\n");
        printf("3 - Chamar paciente\n");
        printf("4 - Finalizar atendimento\n");
        printf("5 - Mostrar painel\n");
        printf("0 - Sair\n");

        opcao = lerNumero("Escolha uma opcao: ", 0, 5);

       switch (opcao) {

    case 1:
        printf("TESTE: Opcao 1 funcionando!\n");
        cadastrarPaciente();
        break;

    case 2:
        printf("TESTE: Opcao 2 funcionando!\n");
        consultarProxima();
        break;

    case 3:
        printf("TESTE: Opcao 3 funcionando!\n");
        chamarPaciente();
        break;

    case 4:
        printf("TESTE: Opcao 4 funcionando!\n");
        finalizarAtendimento();
        break;

    case 5:
        printf("TESTE: Opcao 5 funcionando!\n");
        mostrarPainel();
        break;

    case 0:
        printf("Encerrando sistema!\n");
        break;

    default:
        printf("Opcao invalida!\n");
}
    } while (opcao != 0);

    return 0;
}