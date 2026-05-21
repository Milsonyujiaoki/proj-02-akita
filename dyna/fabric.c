#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// --- A TAREFA (Task) ---
// O "o quê" deve ser feito.
void tarefa_logica(int id) {
    printf("        [Task %d] sendo executada...\n", id);
    sleep(1); // Simula trabalho real
}

// --- A FILA (Queue) ---
// O "onde espera". Usamos um contador simples para fins didáticos.
int fila_de_trabalho = 0;
pthread_mutex_t tranca = PTHREAD_MUTEX_INITIALIZER;

// --- O TRABALHADOR (Worker) ---
// O "quem faz". É uma Thread que representa o Processor.
void* worker(void* arg) {
    int id_operario = *(int*)arg;
    while (1) {
        int tarefa_para_fazer = 0;

        // Tenta pegar um trabalho da fila
        pthread_mutex_lock(&tranca);
        if (fila_de_trabalho > 0) {
            tarefa_para_fazer = fila_de_trabalho;
            fila_de_trabalho--; // Retira da fila
            printf("Worker %d: Peguei a task %d da fila.\n", id_operario, tarefa_para_fazer);
        }
        pthread_mutex_unlock(&tranca);

        if (tarefa_para_fazer > 0) {
            tarefa_logica(tarefa_para_fazer); // Executa a Task
        } else {
            usleep(100000); // Dorme 100ms se não houver trabalho (evita fritar o CPU)
        }
    }
    return NULL;
}

int main() {
    // --- CRIANDO O WORKER (Thread) ---
    pthread_t operario_1;
    int id1 = 1;
    pthread_create(&operario_1, NULL, worker, &id1);

    pthread_t operario_2;
    int id2 = 2;
    pthread_create(&operario_2, NULL, worker, &id2);

    pthread_t operario_3;
        int id3 = 3;
        pthread_create(&operario_3, NULL, worker, &id3);

    // --- O AGENDADOR (Scheduler) ---
    // A Main age como Scheduler: decide quando colocar tarefas na fila.
    for (int i = 1; i <= 3; i++) {
        printf("Main (Scheduler): Agendando Task %d...\n", i);
        
        pthread_mutex_lock(&tranca);
        fila_de_trabalho = i; // Coloca na fila
        pthread_mutex_unlock(&tranca);

        sleep(2); // Espera um pouco antes de mandar a próxima
    }

    printf("Main: Todas as tarefas enviadas. Aguardando fim...\n");
    sleep(5);
    return 0;
}
