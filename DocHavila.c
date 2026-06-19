#include <stdio.h>
#include <stdint.h>

/* Exibe um valor de 8 bits em binário */
void imprimirBinario(uint8_t valor) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (valor >> i) & 1);
    }
}

/* Interpretação em Sinal-Magnitude (SM) */
int sinalMagnitude(uint8_t valor) {
    int sinal = (valor >> 7) & 1;
    int magnitude = valor & 0x7F;

    return sinal ? -magnitude : magnitude;
}

/* Rotação circular para a esquerda */
uint8_t rotacaoEsquerda(uint8_t valor, int n) {
    return (uint8_t)((valor << n) | (valor >> (8 - n)));
}

/* Rotação circular para a direita */
uint8_t rotacaoDireita(uint8_t valor, int n) {
    return (uint8_t)((valor >> n) | (valor << (8 - n)));
}

int main() {

    uint8_t palavra = 0b11001010;   // mesmo valor da imagem
    uint8_t mascara = 0b00001111;

    printf("===== PALAVRA ORIGINAL =====\n");
    printf("Binario: ");
    imprimirBinario(palavra);

    printf("\nUInt: %u", palavra);
    printf("\nSM:   %d", sinalMagnitude(palavra));
    printf("\n2C:   %d\n", (int8_t)palavra);

    /* ==========================
       OPERACOES BIT A BIT
       ========================== */

    printf("\n--- AND (&) - Desligar Bits ---\n");

    printf("Dado:      ");
    imprimirBinario(palavra);

    printf("\nMascara:   ");
    imprimirBinario(mascara);

    uint8_t andResult = palavra & mascara;

    printf("\nResultado: ");
    imprimirBinario(andResult);
    printf("\n");

    printf("\n--- OR (|) - Ligar Bits ---\n");

    printf("Dado:      ");
    imprimirBinario(palavra);

    printf("\nMascara:   ");
    imprimirBinario(mascara);

    uint8_t orResult = palavra | mascara;

    printf("\nResultado: ");
    imprimirBinario(orResult);
    printf("\n");

    printf("\n--- XOR (^) - Alternar Bits ---\n");

    printf("Dado:      ");
    imprimirBinario(palavra);

    printf("\nMascara:   ");
    imprimirBinario(mascara);

    uint8_t xorResult = palavra ^ mascara;

    printf("\nResultado: ");
    imprimirBinario(xorResult);
    printf("\n");

    /* ==========================
       SHIFTS
       ========================== */

    printf("\n--- Shift Logico para Esquerda (<< 2) ---\n");

    printf("Antes:  ");
    imprimirBinario(palavra);

    uint8_t shl = palavra << 2;

    printf("\nDepois: ");
    imprimirBinario(shl);
    printf(" (Descarta bits da esquerda e preenche com 0)\n");

    printf("\n--- Shift Logico para Direita (>> 2) ---\n");

    printf("Antes:  ");
    imprimirBinario(palavra);

    uint8_t shr = palavra >> 2;

    printf("\nDepois: ");
    imprimirBinario(shr);
    printf(" (Preenche com 0 na esquerda)\n");

    printf("\n--- Shift Aritmetico para Direita (>> 2) ---\n");

    printf("Antes:  ");
    imprimirBinario(palavra);

    int8_t valorSinal = (int8_t)palavra;
    int8_t sar = valorSinal >> 2;

    printf("\nDepois: ");
    imprimirBinario((uint8_t)sar);
    printf(" (Mantem o bit de sinal %d)\n",
           (palavra >> 7) & 1);

    /* ==========================
       ROTACOES CIRCULARES
       ========================== */

    printf("\n--- Rotacao Circular para Esquerda (ROL 2) ---\n");

    printf("Antes:  ");
    imprimirBinario(palavra);

    uint8_t rol = rotacaoEsquerda(palavra, 2);

    printf("\nDepois: ");
    imprimirBinario(rol);
    printf(" (Bits que saem pela esquerda entram pela direita)\n");

    printf("\n--- Rotacao Circular para Direita (ROR 2) ---\n");

    printf("Antes:  ");
    imprimirBinario(palavra);

    uint8_t ror = rotacaoDireita(palavra, 2);

    printf("\nDepois: ");
    imprimirBinario(ror);
    printf(" (Bits que saem pela direita entram pela esquerda)\n");

    return 0;
}