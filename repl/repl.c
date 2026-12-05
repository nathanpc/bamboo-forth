/**
 * repl.c
 * The Bamboo Forth REPL.
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#include <stdio.h>

#include "../forth/forth.h"

int main(int argc, char **argv) {
	/* Initialize the REPL. */
	printf("Bamboo Forth v0.1a\n");
	forth_init();

	/* Test the stack. */
	stack_dump();
	printf("\n");
	stack_push(cell_create_num(123));
	stack_push(cell_create_num(456));
	stack_push(cell_create_num(789));
	stack_dump();
	printf("\n");
	cell_free(stack_pop());
	cell_free(stack_pop());
	stack_push(cell_create_num(1000));
	stack_dump();
	printf("\n");
	word_exec(dict_find("+"));
	stack_dump();
	printf("\n");

	/* Destroy the Forth machine. */
	forth_destroy();
	return 0;
}
