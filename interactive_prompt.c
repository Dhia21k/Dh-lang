#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#ifdef _WIN32
// If we're using the porgram on a windows system
static char line[2048];

// Fake readline function
char* readline(char* prompt) {
	printf("%s", prompt);
	fgets(line, 2048, stdin);
	char *cpy = malloc(strlen(line) + 1);
	strcpy(cpy, line);
	cpy[strlen(cpy) - 1] = '\0';
	return cpy;
}

// Fake add_history function
void add_history(char* foo) {}

#else
// Using the system on MAC or LINUX
#include <editline/readline.h>
#include <editline/history.h>

static char* line;
#endif

int main(int argc, char* argv[]) {
	puts("Dh-lang version 0.0.0.1");
	puts("Press Ctrl-c to quit");
	puts(" ");
	while(true) {
		line = readline("Dh> ");	

		if (line) {
			add_history(line);
		}
		printf("This is your input: %s\n", line);
		free(line);
	}
	return 0;
}
