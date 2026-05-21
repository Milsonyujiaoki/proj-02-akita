#include <stdio.h>

int corrotina_exemplo() {
    static int estado = 0; // Memória da corrotina
    
    switch(estado) {
        case 0: 
            printf("Corrotina: Iniciou\n");
            estado = 1;
            return 1; // "Yield" (Cede o controle)
            
        case 1:
            printf("Corrotina: Retomou e finalizou\n");
            estado = 0;
            return 0;
    }
    return 0;
}

int main() {
    printf("Main: Chamando 1\n");
    corrotina_exemplo();
    
    printf("Main: Fazendo outra coisa...\n");
    
    printf("Main: Chamando 2\n");
    corrotina_exemplo();
    
    return 0;
}
