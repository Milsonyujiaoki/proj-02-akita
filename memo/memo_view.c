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
	printf("Endereço na memória de msg em f1:%p\n", (void*)&msg);
	size_t tamanho = ft_strlen(msg);
			for(size_t i = 0;i<tamanho;i++){
				//printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(msg+i));
				printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(&msg+i));
			}
	print_array(msg);
	return;
}

int main(){
	printf("\n\nAqui vou apenas declarar uma string\n");
	char msg[]="Hello World"; //12 espaços na memória contando espaço em branco e '0\'
	
	printf("msg em main:%s\n", msg);
	
	//printf("msg em main:%p\n", msg);
	printf("Endereço na memória de msg em main:%p\n", (void*)&msg);

	size_t tamanho = ft_strlen(msg);
			for(size_t i = 0;i<tamanho;i++){
				//printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(msg+i));
				printf("Char do array: %c | endereço na memória: %p\n",msg[i],(void*)(&msg+i));
			}

	printf("\n\nAgora que sei onde esta cada char do array vamos ver como se comporta com funções\n\n");
	f1(msg);
	printf("\n\nComo pode Observar, o array foi alocado em outro local da memória -STACK\n");
	
	return 0;
}
