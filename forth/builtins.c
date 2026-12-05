/**
 * builtins.c
 * Bamboo's C functions for built-in words.
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#include "builtins.h"

#include "stack.h"

/**
 * + ( x y -- x+y )
 */
void bf_add(void) {
	cell_t *x, *y;

	/* Pop numbers from the stack. */
	/* TODO: Check if the stack isn't empty. */
	x = stack_pop();
	y = stack_pop();

	/* Add the two numbers and push the result into the stack. */
	stack_push(cell_create_num(CELL_CAST(x, fnum_t) + CELL_CAST(y, fnum_t)));

	/* Free the used cells. */
	cell_free(x);
	cell_free(y);
}
