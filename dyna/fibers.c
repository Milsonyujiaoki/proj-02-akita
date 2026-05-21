#include <stdio.h>
#include <ucontext.h>

ucontext_t contexto_main, contexto_fiber;
char stack[16384];

void funcao_fiber() {
    printf("Fiber: Comecei a trabalhar...\n");
    // Troca de volta para a main (Yield)
    swapcontext(&contexto_fiber, &contexto_main); 
    
    printf("Fiber: Voltei para terminar!\n");
    // Volta para a main ao terminar
    swapcontext(&contexto_fiber, &contexto_main);
}

int main() {
    getcontext(&contexto_fiber);
    contexto_fiber.uc_stack.ss_sp = stack;
    contexto_fiber.uc_stack.ss_size = sizeof(stack);
    contexto_fiber.uc_link = &contexto_main;
    makecontext(&contexto_fiber, funcao_fiber, 0);

    printf("Main: Alternando para a Fiber\n");
    swapcontext(&contexto_main, &contexto_fiber);

    printf("Main: Fiber pausada. Executando algo aqui...\n");

    printf("Main: Retomando a Fiber\n");
    swapcontext(&contexto_main, &contexto_fiber);

    printf("Main: Fim.\n");
    return 0;
}
