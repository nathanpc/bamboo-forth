/**
 * stack.c
 * Forth stack implementation
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#include "stack.h"

#include <stdlib.h>
#include <stdio.h>

/* Internal state variables. */
cell_t* empty_cell;
cell_t* stack_top;

/**
 * Initializes the stack.
 */
void stack_init(void) {
	empty_cell = cell_create(CELL_TYPE_EMPTY, NULL, NULL);
	stack_top = empty_cell;
}

/**
 * Frees any memory allocated by the Forth stack and invalidates its state.
 */
void stack_destroy(void) {
	/* Pop all cells in the stack. */
	while (stack_top != empty_cell)
		cell_free(stack_pop());

	/* Free the empty cell and invalidate everything. */
	cell_free(empty_cell);
	stack_top = NULL;
	empty_cell = NULL;
}

/**
 * Allocates memory and populates a cell object.
 *
 * @param type  Type of variable contained within this cell.
 * @param value Pointer to the cell's value.
 * @param next  Next cell in the stack (previous TOS).
 *
 * @return Newly allocated and populated cell object. If any error occurs during
 *         allocation, NULL is returned and no memory gets allocated.
 *
 * @see cell_free
 */
cell_t* cell_create(cell_type_t type, void* value, cell_t* next) {
	/* Allocate the memory for the cell object. */
	cell_t* cell = (cell_t*)malloc(sizeof(cell_t));
	if (cell == NULL)
		return NULL;

	/* Populate the cell. */
	cell->type = type;
	cell->value = value;
	cell->next = next;

	return cell;
}

/**
 * Allocates memory and populates a numeric cell object.
 *
 * @param value Numerical value to be stored in the cell.
 *
 * @return Newly allocated and populated numeric cell object or NULL if any
 *         errors occurred.
 *
 * @see cell_create
 * @see cell_free
 */
cell_t* cell_create_num(fnum_t value) {
	cell_t* cell;
	fnum_t* num;

	/* Allocate the value and populate it. */
	num = (fnum_t*)malloc(sizeof(fnum_t));
	if (num == NULL)
		return NULL;
	*num = value;

	/* Allocate the cell object. */
	cell = cell_create(CELL_TYPE_NUMBER, (void*)num, NULL);
	if (cell == NULL)
		free(num);

	return cell;
}

/**
 * Frees and invalidates a stack cell object.
 *
 * @param cell Stack cell object to be destroyed.
 */
void cell_free(cell_t* cell) {
	/* Check if there's a need to free this object. */
	if (cell == NULL)
		return;

	/* Dispose of the value first. */
	if (cell->value)
		free(cell->value);
	cell->value = NULL;

	/* Invalidate and free the object. */
	cell->type = CELL_TYPE_INVALID;
	free(cell);
}

/**
 * Pushes a new cell to the top of the stack.
 *
 * @warning This function will set the next value in the pushed cell object to
 *          point to the last object in the stack.
 *
 * @param cell Cell to be pushed to the top of the stack.
 */
void stack_push(cell_t* cell) {
	cell->next = stack_top;
	stack_top = cell;
}

/**
 * Pops an cell from the top of the stack.
 *
 * @warning Keeps returning the empty cell when the end of the stack is reached.
 *
 * @return Cell object that was at the top of the stack.
 */
cell_t* stack_pop(void) {
	cell_t *tos = stack_top;

	/* Keep returning the empty cell if the stack has reached its end. */
	if (stack_top == empty_cell)
		return empty_cell;

	/* Move to the next cell and return the previous TOS cell. */
	stack_top = stack_top->next;
	return tos;
}

/**
 * Prints the cell value according to its type.
 *
 * @param cell Cell object to have its value printed out.
 */
void cell_print(const cell_t* cell) {
	switch (cell->type) {
	case CELL_TYPE_INVALID:
		printf("INVALID %p", cell->value);
		break;
	case CELL_TYPE_EMPTY:
		printf("*empty*");
		break;
	case CELL_TYPE_NUMBER:
		printf("%f", CELL_CAST(cell, fnum_t));
		break;
	default:
		printf("UNKNOWN %p", cell->value);
	}
}

/**
 * Dumps the contents of the stack for debugging purposes.
 */
void stack_dump(void) {
	int i;
	cell_t *cell;

	/* Loop through the entire stack dumping its contents. */
	i = 0;
	cell = stack_top;
	do {
		/* Print the cell contents with an index. */
		printf("%d: ", i);
		cell_print(cell);
		printf(" (%c)\n", cell->type);

		/* Go to the next cell. */
		cell = cell->next;
		i++;
	} while (cell != NULL);
}
