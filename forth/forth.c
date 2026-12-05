/**
 * forth.c
 * A simple concatenative language, similar to Forth, with a focus on
 * mathematical calculation.
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#include "forth.h"

/**
 * Initializes the Forth machine and initial state.
 */
void forth_init(void) {
	stack_init();
}

/**
 * Frees any memory allocated by the Forth machine and destroys all internal
 * state.
 */
void forth_destroy(void) {
	stack_destroy();
}
