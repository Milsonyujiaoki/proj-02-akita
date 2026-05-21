#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

struct Person {
    char nome[10];
    uint8_t age;
    uint8_t height;
};

char *ft_strcpy(char *dest, const char *src){
	char *start = dest;
	while((*dest++ = *src++)){}
	return start;
}

int main() { // Alterado para int main por boa prática
    struct Person person;
    
    ft_strcpy(person.nome, "Fabio");
    person.age = 43;
    person.height = 172;

	// Usando o nome do tipo (struct Person)
	printf("Tamanho da struct Person: %zu bytes\n", sizeof(struct Person));
	
	// OU usando o nome da variavel (person)
	printf("Tamanho da variavel person: %zu bytes\n", sizeof(person));
    

    printf("--- DADOS E ENDERECOS ---\n");
    
    // %p formata automaticamente para hexadecimal de ponteiro
    printf("Nome: %s | Endereco: %p\n", person.nome, (void*)&person.nome);
    printf("Idade: %" PRIu8 " | Endereco: %p\n", person.age, (void*)&person.age);
    printf("Altura: %" PRIu8 " | Endereco: %p\n", person.height, (void*)&person.height);
    
    // Endereço da struct completa
    printf("Struct Person (inicio): %p\n", (void*)&person);

    return 0;
}
