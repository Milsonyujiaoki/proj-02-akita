#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef unsigned int Item;        // Equivalente ao 'I' do Python (unsigned int)

typedef struct {
    Item *data;
    size_t size;
    size_t capacity;
} DynamicArray;

// Função para criar array
DynamicArray* create_array(size_t initial_capacity) {
    DynamicArray *arr = malloc(sizeof(DynamicArray));
    arr->data = malloc(initial_capacity * sizeof(Item));
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}

// Função para adicionar elemento (append)
void append(DynamicArray *arr, Item value) {
    if (arr->size >= arr->capacity) {
        arr->capacity *= 2;
        arr->data = realloc(arr->data, arr->capacity * sizeof(Item));
        printf("→ Buffer realocado! Novo endereço base: %p\n", (void*)arr->data);
    }
    arr->data[arr->size++] = value;
}

// Função para fazer dump completo (o que você queria)
void dump_array(DynamicArray *arr) {
    if (arr->size == 0) {
        printf("Array vazio.\n");
        return;
    }

    printf("\n=== Dump do Array em C ===\n");
    printf("Endereço base: %p\n", (void*)arr->data);
    printf("Quantidade de itens: %zu\n", arr->size);
    printf("Tamanho por item: %zu bytes\n", sizeof(Item));
    printf("Tamanho total: %zu bytes\n\n", arr->size * sizeof(Item));

    // Endereços individuais de cada item
    printf("Endereços individuais:\n");
    for (size_t i = 0; i < arr->size; i++) {
        uintptr_t item_addr = (uintptr_t)arr->data + (i * sizeof(Item));
        printf("  arr[%zu] = %-10u → endereço: %p\n", i, arr->data[i], (void*)item_addr);
    }
    printf("\n");

    // Hex dump do buffer completo
    unsigned char *bytes = (unsigned char*)arr->data;
    size_t total_bytes = arr->size * sizeof(Item);

    printf("Hex dump da memória:\n");
    for (size_t i = 0; i < total_bytes; i++) {
        if (i % 16 == 0) {
            if (i > 0) printf("\n");
            printf("%p  ", (void*)(bytes + i));
        }
        printf("%02x ", bytes[i]);
    }
    printf("\n\n");
}

// Libera memória
void free_array(DynamicArray *arr) {
    free(arr->data);
    free(arr);
}

// ==================== MAIN ====================
int main() {
    DynamicArray *numbers = create_array(4);

    printf("Endereço do ponteiro 'data': %p\n\n", (void*)&numbers->data);

    // Simulando appends
    for (int i = 0; i < 12; i++) {
        append(numbers, i * 10);
        dump_array(numbers);
    }

    free_array(numbers);
    return 0;
}
