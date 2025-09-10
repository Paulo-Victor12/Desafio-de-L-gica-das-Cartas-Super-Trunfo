#include <stdio.h>

// Função para exibir o menu de seleção de atributos
void exibirMenu(int excluirOpcao) {
    printf("\nEscolha um atributo para comparar:\n");
    if (excluirOpcao != 1) printf("1. População\n");
    if (excluirOpcao != 2) printf("2. Área\n");
    if (excluirOpcao != 3) printf("3. PIB\n");
    if (excluirOpcao != 4) printf("4. Pontos Turísticos\n");
    if (excluirOpcao != 5) printf("5. Densidade Demográfica\n");
    printf("Opção: ");
}

// Função auxiliar para obter o valor do atributo de uma carta
float obterValorAtributo(int opcao, unsigned long int pop, float area, float pib, int pontos) {
    switch (opcao) {
        case 1: return (float)pop;
        case 2: return area;
        case 3: return pib;
        case 4: return (float)pontos;
        case 5: return pop / area; // densidade
        default: return 0.0;
    }
}

int main() {
    // Dados da Carta 1
    char pais1[] = "Brasil";
    unsigned long int populacao1 = 203000000;
    float area1 = 8515767.0;
    float pib1 = 2200.0; // bilhões
    int pontos1 = 12;
    float densidade1 = populacao1 / area1;

    // Dados da Carta 2
    char pais2[] = "Argentina";
    unsigned long int populacao2 = 46000000;
    float area2 = 2780400.0;
    float pib2 = 500.0; // bilhões
    int pontos2 = 8;
    float densidade2 = populacao2 / area2;

    // Escolha dos atributos
    int atributo1 = 0, atributo2 = 0;

    // Escolha do primeiro atributo
    exibirMenu(0);
    scanf("%d", &atributo1);

    // Validação
    if (atributo1 < 1 || atributo1 > 5) {
        printf("Atributo inválido! Encerrando o programa.\n");
        return 1;
    }

    // Escolha do segundo atributo
    exibirMenu(atributo1);
    scanf("%d", &atributo2);

    // Validação
    if (atributo2 < 1 || atributo2 > 5 || atributo2 == atributo1) {
        printf("Atributo inválido ou repetido! Encerrando o programa.\n");
        return 1;
    }

    // Obter os valores para os atributos escolhidos
    float valor1_attr1 = obterValorAtributo(atributo1, populacao1, area1, pib1, pontos1);
    float valor2_attr1 = obterValorAtributo(atributo1, populacao2, area2, pib2, pontos2);

    float valor1_attr2 = obterValorAtributo(atributo2, populacao1, area1, pib1, pontos1);
    float valor2_attr2 = obterValorAtributo(atributo2, populacao2, area2, pib2, pontos2);

    // Exibir os atributos usados
    printf("\n--- Comparação entre %s e %s ---\n", pais1, pais2);

    // Função auxiliar para nome dos atributos
    char* nomeAtributo(int opcao) {
        switch (opcao) {
            case 1: return "População";
            case 2: return "Área";
            case 3: return "PIB";
            case 4: return "Pontos Turísticos";
            case 5: return "Densidade Demográfica";
            default: return "Desconhecido";
        }
    }

    // Exibir valores comparados
    printf("\nAtributo 1: %s\n", nomeAtributo(atributo1));
    printf("%s: %.2f\n", pais1, valor1_attr1);
    printf("%s: %.2f\n", pais2, valor2_attr1);

    printf("\nAtributo 2: %s\n", nomeAtributo(atributo2));
    printf("%s: %.2f\n", pais1, valor1_attr2);
    printf("%s: %.2f\n", pais2, valor2_attr2);

    // Inverter lógica para densidade (menor vence)
    float pontoCarta1_attr1 = (atributo1 == 5) ? (1.0 / valor1_attr1) : valor1_attr1;
    float pontoCarta2_attr1 = (atributo1 == 5) ? (1.0 / valor2_attr1) : valor2_attr1;

    float pontoCarta1_attr2 = (atributo2 == 5) ? (1.0 / valor1_attr2) : valor1_attr2;
    float pontoCarta2_attr2 = (atributo2 == 5) ? (1.0 / valor2_attr2) : valor2_attr2;

    // Soma dos pontos
    float soma1 = pontoCarta1_attr1 + pontoCarta1_attr2;
    float soma2 = pontoCarta2_attr1 + pontoCarta2_attr2;

    // Exibir somas
    printf("\nSoma dos atributos:\n");
    printf("%s: %.2f\n", pais1, soma1);
    printf("%s: %.2f\n", pais2, soma2);

    // Resultado final com operador ternário
    printf("\nResultado: %s\n", 
        (soma1 > soma2) ? pais1 : 
        (soma2 > soma1) ? pais2 : 
        "Empate!");

    return 0;
}
