#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_SERVIDORES 3

// Simulação de um Servidor de Backend
typedef struct {
    int id;
    int requisicoes_processadas;
    pthread_mutex_t lock;
} Servidor;

Servidor cluster[NUM_SERVIDORES];

// Função que simula o trabalho do servidor
void* processar_no_servidor(void* arg) {
    Servidor* s = (Servidor*)arg;
    while(1) {
        // Simulando espera por requisição direcionada a este servidor
        // Na prática, aqui haveria uma fila por servidor
        sleep(1); 
    }
    return NULL;
}

// Lógica do Load Balancer
void load_balancer_round_robin(int requisicao_id) {
    static int proximo_servidor = 0;
    
    int index = proximo_servidor;
    
    pthread_mutex_lock(&cluster[index].lock);
    cluster[index].requisicoes_processadas++;
    printf("[Load Balancer] Direcionando Requisição %d -> Servidor %d (Total no servidor: %d)\n", 
            requisicao_id, cluster[index].id, cluster[index].requisicoes_processadas);
    pthread_mutex_unlock(&cluster[index].lock);

    // Incrementa para o próximo (Round Robin)
    proximo_servidor = (proximo_servidor + 1) % NUM_SERVIDORES;
}

int main() {
    pthread_t threads[NUM_SERVIDORES];

    // Inicializa o Cluster de Servidores
    for(int i = 0; i < NUM_SERVIDORES; i++) {
        cluster[i].id = i + 1;
        cluster[i].requisicoes_processadas = 0;
        pthread_mutex_init(&cluster[i].lock, NULL);
        pthread_create(&threads[i], NULL, processar_no_servidor, &cluster[i]);
    }

    printf("--- Iniciando Load Balancer (Algoritmo: Round Robin) ---\n");

    // Simula a chegada de 10 requisições externas
    for(int i = 1; i <= 10; i++) {
        load_balancer_round_robin(i);
        usleep(200000); // Intervalo entre requisições
    }

    printf("--- Resumo de Carga ---\n");
    for(int i = 0; i < NUM_SERVIDORES; i++) {
        printf("Servidor %d processou %d requisições.\n", cluster[i].id, cluster[i].requisicoes_processadas);
    }

    return 0;
}
