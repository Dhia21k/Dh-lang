#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "mpc.h"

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

// int num_leaves(mpc_ast_t* tree);
// int num_branches(mpc_ast_t* tree);
// void max_children(mpc_ast_t* tree, double* max);
long eval(mpc_ast_t* t);
long eval_op(long x, char* op, long y);

int main(int argc, char* argv[]) {

	// We'll do some parsing in here
	mpc_parser_t* Number = mpc_new("number");
	mpc_parser_t* Operator = mpc_new("operator");
	mpc_parser_t* Expression = mpc_new("exp");
	mpc_parser_t* Maths = mpc_new("maths");

	mpca_lang(MPCA_LANG_DEFAULT,
		" number : /-?[0-9]+(,[0-9]+)?/ ; "
		" operator : '+' | '-' | '*' | '/' | '%' | \"min\" | \"max\" | '^' ; "
		" exp :  <number> | '('<operator> <exp>+')'; " 
		" maths : /^/ <operator> <exp>+ /$/ ;",
		Number, Operator, Expression, Maths);
	// 2 + 3 * (1 / 2)
	// mpca_lang(MPCA_LANG_DEFAULT,
	// 	" number : /-?[0-9]+(,[0-9]+)?/ ; "
	// 	" operator : '+' | '-' | '*' | '/' | '%' ; "
	// 	" exp : <number> (<operator> <number>)* | '('<exp>')' ; " 
	// 	" maths : /^/ <exp> (<operator> <exp>)* /$/ ;",
	// 	Number, Operator, Expression, Maths);
	// ^ "res"?p[io]te? $
	// This was wrong, and what I could've done was:
	// ^(respite|p[io]t)$ for easier work
	// exp : <number> | ( <maths> )
	// maths : /^/ <exp> <operator> <exp>


	puts("Dh-lang version 0.0.0.1");
	puts("Press Ctrl-c to quit");
	puts(" ");
	mpc_result_t res;
	while(true) {
		line = readline("Dh> ");	

		if (line) {
			add_history(line);
		}

		// We'll work with the command we're given
		if (mpc_parse("<stdin>", line, Maths, &res)) {
			mpc_ast_print(res.output);
			printf("%li\n", eval(res.output));
			mpc_ast_delete(res.output);
		} else {
			mpc_err_print(res.error);
			mpc_err_delete(res.error);
		}

		free(line);
	}
	// Cleaning up the parsers we used before quiting
	mpc_cleanup(4, Number, Operator, Expression, Maths);

	return 0;
}

// int num_leaves(mpc_ast_t* tree) {
// 	if (tree->children_num == 0) return 1;
// 	
// 	int total = 0;
// 	for (int i = 0; i < tree->children_num; i++) {
// 		total += num_leaves(tree->children[i]);
// 	}
// 	return total;
// }
// 
// int num_branches(mpc_ast_t* tree) {
// 	if (tree->children_num == 0) return 0;
// 	
// 	int total = 0;
// 	for (int i = 0; i < tree->children_num; i++) {
// 		total += num_branches(tree->children[i]);
// 	}
// 	return 1 + total;
// }
// 
// void max_children(mpc_ast_t* tree, double* max) {
// 	for (int i = 0; i < tree->children_num; i++) {
// 		max_children(tree->children[i], max);
// 	}
// 	*max = fmax(*max, (double) tree->children_num);
// 	return;
// }

// I didn't make this one because I don't understand how does the parser
// work internally, if I knew I guarentee that I'll work on it myself
long eval(mpc_ast_t* t) {
	if (strstr(t->tag, "number")) return atoi(t->contents);
	
	// This is because the operator is always the second child
	char *op = t->children[1]->contents;
	
	long res = eval(t->children[2]);

	for (int i = 3; strstr(t->children[i]->tag, "exp"); i++) {
		res = eval_op(res, op, eval(t->children[i]));
	}
	return res;
}

/* Use operator string to see which operation to perform */
long eval_op(long x, char* op, long y) {
  if (strcmp(op, "+") == 0) { return x + y; }
  if (strcmp(op, "-") == 0) { return x - y; }
  if (strcmp(op, "*") == 0) { return x * y; }
  if (strcmp(op, "/") == 0) { return x / y; }
  if (strcmp(op, "%") == 0) { return x % y; }
  if (strcmp(op, "^") == 0) { return (long) pow((float) x, (float) y); }
  if (strcmp(op, "min") == 0) { return fmin((float) x, (float) y); }
  if (strcmp(op, "max") == 0) { return fmax((float) x, (float) y); }
  return 0;
}
