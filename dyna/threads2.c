#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <stdint.h>

typedef unsigned short Item;     // Equivalente ao 'H' do Python (unsigned short = 2 bytes)

typedef struct {
    Item *data;
    size_t size;
    size_t capacity;
} DynamicArray;

DynamicArray *numbers;

// Função para criar o array
DynamicArray* create_array(size_t initial_capacity) {
    DynamicArray *arr = malloc(sizeof(DynamicArray));
    arr->data = malloc(initial_capacity * sizeof(Item));
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}

// Append
void append(DynamicArray *arr, Item value) {
    if (arr->size >= arr->capacity) {
        arr->capacity *= 2;
        arr->data = realloc(arr->data, arr->capacity * sizeof(Item));
        printf("→ Buffer realocado! Novo endereço: %p\n", (void*)arr->data);
    }
    arr->data[arr->size++] = value;
}

// Dump (para visualizar endereços)
void dump_array(const char *label) {
    printf("\n=== %s ===\n", label);
    printf("Endereço base: %p | Itens: %zu | Tamanho total: %zu bytes\n", 
           (void*)numbers->data, numbers->size, numbers->size * sizeof(Item));
    
    printf("Valores: ");
    for (size_t i = 0; i < numbers->size; i++) {
        printf("%u ", numbers->data[i]);
    }
    printf("\n");

    // Endereços individuais
    printf("Endereços dos itens:\n");
    for (size_t i = 0; i < numbers->size; i++) {
        uintptr_t addr = (uintptr_t)numbers->data + (i * sizeof(Item));
        printf("  [%zu] = %-5u → %p\n", i, numbers->data[i], (void*)addr);
    }
}

// ==================== THREADS ====================

pthread_mutex_t lock;

void* func1(void* arg) {
    pthread_mutex_lock(&lock);
    printf("Thread 1: Iniciando appends...\n");
    
    for (int i = 0; i < 5; i++) {
        append(numbers, i * 10);
    }
    
    pthread_mutex_unlock(&lock);
    return NULL;
}

void* func2(void* arg) {
    pthread_mutex_lock(&lock);
    printf("Thread 2: Iniciando appends...\n");
    
    for (int i = 5; i < 10; i++) {
        append(numbers, i * 10);
        usleep(50000);        // 50ms = equivalente aproximado de time.sleep(0.05)
    }
    
    pthread_mutex_unlock(&lock);
    return NULL;
}

// Medir tempo de execução
double get_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

int main() {
    numbers = create_array(4);
    pthread_mutex_init(&lock, NULL);

    printf("Endereço do ponteiro 'numbers->data': %p\n\n", (void*)&numbers->data);

    // ==================== Medição de tempo ====================
    
    double start1 = get_time_ms();
    pthread_t t1;
    pthread_create(&t1, NULL, func1, NULL);
    pthread_join(t1, NULL);
    double end1 = get_time_ms();
    
    printf("Tempo da Thread 1: %.3f ms\n\n", end1 - start1);

    double start2 = get_time_ms();
    pthread_t t2;
    pthread_create(&t2, NULL, func2, NULL);
    pthread_join(t2, NULL);
    double end2 = get_time_ms();
    
    printf("Tempo da Thread 2: %.3f ms\n", end2 - start2);

    // Dump final
    dump_array("ESTADO FINAL DO ARRAY");

    // Limpeza
    free(numbers->data);
    free(numbers);
    pthread_mutex_destroy(&lock);

    return 0;
}
