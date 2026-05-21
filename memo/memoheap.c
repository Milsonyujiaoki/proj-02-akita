#include <stdio.h>
#include <stdlib.h>


char *ft_strcpy(char *dest, const char *src){
	size_t i = 0;

	while (src[i]!= '\0'){
		dest[i] = src[i];
		i++;
	}

	dest[i] = '\0';

	return dest;
}


int main(){

	char hello[] = "Hello World";
	printf("\n\nFrom main: %p\n",(void*)&hello);

	char *hello2 = malloc(sizeof(hello));
	ft_strcpy(hello2, hello);
	printf("hello2: %p\n", hello2);

	char *hello3 = hello2 + 6;
	printf("from hello2: %s\n", hello2);
	printf("from hello3: %s\n", hello3);
	printf("hello3: %p\n", hello3);

	free(hello2);
	return 0;
}
