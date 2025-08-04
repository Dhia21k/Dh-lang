#include <stdio.h>
#include <stdlib.h>

typedef char* string;

int main(int argc, char* argv[]) {	
	string in = NULL;
	size_t len = 0;
	puts("What is your name?");	
	getline(&in, &len, stdin);
	printf("Hello: %s", in);
	free(in);
	return 0;
}
