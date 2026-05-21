#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#define Class struct

char *ft_strcpy(char *dest, const char *src){
    char *start = dest;
    while((*dest++ = *src++)){}
    return start;    
}

Class Person {
    char nome[10];
    uint8_t age;
    uint8_t height;
    void(*show)(Class Person *);
};

void printPerson(Class Person *self){
    printf("--- DADOS E ENDERECOS ---\n");
    printf("Nome: %s | Endereco: %p\n", self->nome, (void*)&self->nome);
    printf("Idade: %" PRIu8 " | Endereco: %p\n", self->age, (void*)&self->age);
    printf("Altura: %" PRIu8 " | Endereco: %p\n", self->height, (void*)&self->height);
}

Class Person * newPerson(
    char nome[],
    uint8_t age,
    uint8_t height) {
        // Alocamos a memória
        Class Person *self = (Class Person *) malloc(sizeof(Class Person));
        
        // Verificamos se o malloc funcionou (boa prática!)
        if (self == NULL) return NULL;

        // Agora usamos 'self' porque declaramos ele acima
        ft_strcpy(self->nome, nome); // Usando o parâmetro passado
        self->age = age;             // Usando o parâmetro passado
        self->height = height;       // Usando o parâmetro passado

        self->show = &printPerson;
        return self;
    }

int main() {
    // Criando a instância via construtor
    Class Person *person2 = newPerson("Yuji", 25, 174);

    if (person2 != NULL) {
        person2->show(person2);
        
        // Importante: Como você usou malloc, precisa dar free
        free(person2);
    }

    return 0;
}
