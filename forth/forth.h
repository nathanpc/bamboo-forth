/**
 * forth.h
 * A simple concatenative language, similar to Forth, with a focus on
 * mathematical calculation.
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#ifndef BAMBOO_FORTH_H
#define BAMBOO_FORTH_H

#include "stack.h"
#include "dict.h"

/* Initialization and destruction. */
void forth_init(void);
void forth_destroy(void);

#endif /* BAMBOO_FORTH_H */
