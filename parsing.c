#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "mpc.h"

#ifdef _WIN32
// If we're using the porgram on a windows system
static char line[2048];

// fake readline function
char* readline(char* prompt) {
	printf("%s", prompt);
	fgets(line, 2048, stdin);
	char *cpy = malloc(strlen(line) + 1);
	strcpy(cpy, line);
	cpy[strlen(cpy) - 1] = '\0';
	return cpy;
}

// fake add_history function
void add_history(char* foo) {}

#else
// using the system on mac or linux
#include <editline/readline.h>
#include <editline/history.h>

static char* line;
#endif

typedef struct {
	int type;
	long num;
	int err;
} lval;

enum { LVAL_NUM, LVAL_ERR };

enum { LERR_DIV_ZERO, LERR_BAD_OP, LERR_BAD_NUM };

lval eval(mpc_ast_t* t);
lval eval_op(lval x, char* op, lval y);
lval lval_num(long x);
lval lval_err(int x);
void lval_print(lval v);
void lval_println(lval v);

int main(int argc, char* argv[]) {

	mpc_parser_t* number = mpc_new("number");
	mpc_parser_t* operator = mpc_new("operator");
	mpc_parser_t* expression = mpc_new("exp");
	mpc_parser_t* maths = mpc_new("maths");

	mpca_lang(MPCA_LANG_DEFAULT,
		" number : /-?[0-9]+(,[0-9]+)?/ ; "
		" operator : '+' | '-' | '*' | '/' | '%' | \"min\" | \"max\" | '^' ; "
		" exp :  <number> | '('<operator> <exp>+')'; " 
		" maths : /^/ <operator> <exp>+ /$/ ;",
		number, operator, expression, maths);
	
	puts("dh-lang version 0.0.0.1");
	puts("press ctrl-c to quit");
	puts(" ");
	mpc_result_t res;
	while(true) {
		line = readline("dh> ");	

		if (line) {
			add_history(line);
		}

		// we'll work with the command we're given
		if (mpc_parse("<stdin>", line, maths, &res)) {
			mpc_ast_print(res.output);
			lval_println(eval(res.output));
			mpc_ast_delete(res.output);
		} else {
			mpc_err_print(res.error);
			mpc_err_delete(res.error);
		}

		free(line);
	}
	// cleaning up the parsers we used before quiting
	mpc_cleanup(4, number, operator, expression, maths);

	return 0;
}

lval eval(mpc_ast_t* t) {
	if (strstr(t->tag, "number")) {
		errno = 0;
		long x = strtol(t->contents, NULL, 10);
		return errno != ERANGE ? lval_num(x) : lval_err(LERR_BAD_NUM);
	}
	
	// this is because the operator is always the second child
	char *op = t->children[1]->contents;
	
	lval res = eval(t->children[2]);

	for (int i = 3; strstr(t->children[i]->tag, "exp"); i++) {
		res = eval_op(res, op, eval(t->children[i]));
	}
	return res;
}

lval eval_op(lval x, char* op, lval y) {

	if (x.type == LVAL_ERR) return x;
	if (y.type == LVAL_ERR) return y;

	if (strcmp(op, "+") == 0) { return lval_num(x.num + y.num); }
	if (strcmp(op, "-") == 0) { return lval_num(x.num - y.num); }
	if (strcmp(op, "*") == 0) { return lval_num(x.num * y.num); }
	if (strcmp(op, "/") == 0) {
		if (y.num == 0) return lval_err(LERR_DIV_ZERO);

		return lval_num(x.num / y.num);
	}
	return lval_err(LERR_BAD_OP);
}

lval lval_num(long x) {
	lval v;
	v.type = LVAL_NUM;
	v.num = x;
	return v;
}

lval lval_err(int x) {
	lval v;
	v.type = LVAL_ERR;
	v.err = x;
	return v;
}

void lval_print(lval v) {
	switch (v.type) {
		case LVAL_NUM: printf("%li", v.num); break;
		case LVAL_ERR:
			       if (v.err == LERR_DIV_ZERO) {
				       printf("Error: Division By Zero!");
			       } else if (v.err == LERR_BAD_OP) {
				       printf("Error: Uknown operator!");
			       } else if (v.err == LERR_BAD_NUM) {
				       printf("Error: Operand too Large!");
			       } else {
				       printf("Uknown Error!");
			       }
			       break;
	}
}

void lval_println(lval v) { lval_print(v); putchar('\n'); }
			        
