#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>

// Estrutura da Fiber
typedef struct {
    ucontext_t context;
    int ativa;
    char stack[16384];
} Fiber;

ucontext_t main_loop; // O contexto do "Reactor"
Fiber f1, f2;

// Função que simula uma lógica de rede ou banco de dados
// Note como o código parece síncrono (linear)
void tarefa_logica(int id) {
    printf("  [Fiber %d] Passo 1: Iniciando...\n", id);
    
    // Em vez de bloquear a thread, "cedemos" o controle ao Reactor
    printf("  [Fiber %d] Bloqueando para I/O fictício... (Yield)\n", id);
    swapcontext(id == 1 ? &f1.context : &f2.context, &main_loop);
    
    printf("  [Fiber %d] Passo 2: I/O pronto! Finalizando...\n", id);
}

int main() {
    // 1. Configurando a Fiber 1
    getcontext(&f1.context);
    f1.context.uc_stack.ss_sp = f1.stack;
    f1.context.uc_stack.ss_size = sizeof(f1.stack);
    f1.context.uc_link = &main_loop;
    makecontext(&f1.context, (void (*)())tarefa_logica, 1, 1);
    f1.ativa = 1;

    // 2. Configurando a Fiber 2
    getcontext(&f2.context);
    f2.context.uc_stack.ss_sp = f2.stack;
    f2.context.uc_stack.ss_size = sizeof(f2.stack);
    f2.context.uc_link = &main_loop;
    makecontext(&f2.context, (void (*)())tarefa_logica, 1, 2);
    f2.ativa = 1;

    printf("--- Iniciando Reactor (Event Loop) ---\n");

    // 3. O REACTOR (Event Loop)
    // Ele gerencia quais Fibers estão prontas para rodar
    while (f1.ativa || f2.ativa) {
        if (f1.ativa) {
            printf("Reactor: Alternando para Fiber 1\n");
            swapcontext(&main_loop, &f1.context);
            // Se o contexto voltou para cá, a fiber "deu yield" ou terminou
            f1.ativa = (f1.context.uc_stack.ss_flags == 0); // Exemplo simplificado de status
            if (f1.context.uc_link == NULL) f1.ativa = 0; // Marcar como terminada
        }

        if (f2.ativa) {
            printf("Reactor: Alternando para Fiber 2\n");
            swapcontext(&main_loop, &f2.context);
            f2.ativa = 0; // Para este exemplo didático, simulamos uma volta só
        }
        
        printf("Reactor: Ciclo completo. Verificando novos eventos...\n");
        break; // Saindo para não virar loop infinito no terminal
    }

    printf("--- Fim do Programa ---\n");
    return 0;
}
