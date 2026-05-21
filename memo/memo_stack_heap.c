#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Necessário para malloc e free

void f1(char texto[]) {
    printf("Endereco recebido na f1: %p\n", (void*)texto);
}

int main() {
    // 1. STACK: Alocação estática (limpa automaticamente ao sair da função)
    char texto_stack[] = "Hello Stack";
    
    // 2. HEAP: Alocação dinâmica (você controla a vida útil)
    char *texto_heap = (char *)malloc(12 * sizeof(char)); 
    if (texto_heap == NULL) return 1; // Boa prática: checar se a memória foi alocada
    strcpy(texto_heap, "Hello Heap");

    printf("--- ENDERECOS NA STACK (Pilha) ---\n");
    printf("Endereco de texto_stack: %p\n", (void*)texto_stack);
    f1(texto_stack);

    printf("\n--- ENDERECOS NO HEAP (Monte) ---\n");
    printf("Endereco apontado por texto_heap: %p\n", (void*)texto_heap);
    printf("Endereco da VARIAVEL ponteiro (na stack): %p\n", (void*)&texto_heap);
    f1(texto_heap);

    // CRUCIAL: No Heap, você deve devolver a memória manualmente
    free(texto_heap);

    return 0;
}
