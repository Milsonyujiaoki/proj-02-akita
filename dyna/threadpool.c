#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define POOL_SIZE 3  // Número de Threads operárias
#define MAX_TASKS 10 // Capacidade da fila

// 1. Definição da Task (Tarefa)
typedef struct {
    void (*funcao)(int); // Ponteiro para a lógica da tarefa
    int id_argumento;    // Dados que a tarefa usará
} Task;

// 2. Estrutura da Queue (Fila de Tarefas)
Task task_queue[MAX_TASKS];
int task_count = 0;

pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t queue_cond = PTHREAD_COND_INITIALIZER;

// Lógica que as tasks vão executar
void processar_dados(int id) {
    printf("[Task %d] Iniciada. Processando...\n", id);
    sleep(1); // Simula I/O ou processamento
    printf("[Task %d] Concluída.\n", id);
}

// 3. Worker Thread (O operário da ThreadPool)
void* worker(void* arg) {
    int worker_id = *(int*)arg;
    while (1) {
        Task t;

        pthread_mutex_lock(&queue_mutex);
        // Espera até que haja uma Task na Queue
        while (task_count == 0) {
            pthread_cond_wait(&queue_cond, &queue_mutex);
        }

        // Retira a Task da Queue
        t = task_queue[0];
        for (int i = 0; i < task_count - 1; i++) {
            task_queue[i] = task_queue[i + 1];
        }
        task_count--;

        pthread_mutex_unlock(&queue_mutex);

        // Executa a Task fora do lock para não travar a fila
        printf("Thread Operária %d pegou a tarefa.\n", worker_id);
        t.funcao(t.id_argumento);
    }
    return NULL;
}

int main() {
    pthread_t pool[POOL_SIZE];
    int worker_ids[POOL_SIZE];

    // Iniciando a ThreadPool
    for (int i = 0; i < POOL_SIZE; i++) {
        worker_ids[i] = i;
        pthread_create(&pool[i], NULL, worker, &worker_ids[i]);
    }

    // Criando e enviando Tasks para a Queue (como um Event Loop faria)
    for (int i = 0; i < 6; i++) {
        pthread_mutex_lock(&queue_mutex);
        
        Task nova_task = { .funcao = processar_dados, .id_argumento = i };
        task_queue[task_count++] = nova_task;
        printf("Main: Task %d adicionada à fila.\n", i);

        pthread_cond_signal(&queue_cond); // Avisa uma thread que há trabalho
        pthread_mutex_unlock(&queue_mutex);
    }

    // Aguarda para ver o processamento (em um app real seria um loop infinito)
    sleep(5);
    printf("Main: Todas as tarefas foram distribuídas.\n");

    return 0;
}
