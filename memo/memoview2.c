#include <stdio.h>




size_t ft_strlen(const char *str) {
	    const char *start = str;

	    while (*str) {
	     str++;
	     }

	     return (size_t)(str - start);
 }
void print_array(char msg[]){
	size_t tamanho = ft_strlen(msg);
		for(size_t i = 0;i<tamanho;i++){
			//printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(msg+i));
			printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(&msg+i));
		}
	return;
}

void f1(char msg[]){
	printf("Endereço na memória de msg em f1:%p\n\n", (void*)&msg);
	size_t tamanho = ft_strlen(msg);
			for(size_t i = 0;i<tamanho;i++){
				//printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(msg+i));
				printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(&msg+i));
			}
	printf("\n\n Ao chamar em print_array o array é alocado uma terceira vez em outro local\n\n");		
	print_array(msg);
	return;
}

void crash(char msg[]){
	size_t tamanho = ft_strlen(msg);
		for(size_t i = 0;i<tamanho;i++){
			//printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(msg+i));
			printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(&msg+i));
		}
	//crash(msg);
	return;
}

int main(){
	printf("\n\nAqui vou apenas declarar uma string\n\n");
	char msg[]="Hello World"; //12 espaços na memória contando espaço em branco e '0\'
	
	printf("msg em main:%s\n", msg);
	
	//printf("msg em main:%p\n", msg);
	printf("Endereço na memória de msg em main:%p\n\n", (void*)&msg);

	size_t tamanho = ft_strlen(msg);
			for(size_t i = 0;i<tamanho;i++){
				//printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(msg+i));
				printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(&msg+i));
			}

	printf("\n\nAgora que sei onde esta cada char do array vamos ver como se comporta com funções\n\n");
	f1(msg);
	printf("\n\nComo pode Observar, o array foi alocado em outro local da memória -STACK LIFO last in first out\n");
	printf("\n\nResumo: -Existe um tamanho de alocação adicional para array\n\t-Ao mudar a variavel de escopo ela é alocada novamente em outro local\n\t-Ocupa espaço adicional na STACK, se continuar numa interação grande há chance de STACK OVERFLOW\n");

	printf("\n\n Agora vamos fazer outro teste de stack overflow\n");

	printf("Recursividade\n");
	printf("crash(msg)\n");
	printf("Pesquisar: Tail Recursion\nO crash ocorre pois alem de replicar milhares de vezes, há a cada recursão um custo de 16bytes 4 bytes do program counter e 12 do hello world");
	
	return 0;
}
