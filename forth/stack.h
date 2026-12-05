/**
 * stack.h
 * Forth stack implementation
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#ifndef BAMBOO_FORTH_STACK_H
#define BAMBOO_FORTH_STACK_H

/**
 * Casts a cell's value to a specific type.
 *
 * @param cell Pointer to a cell object to have its value cast.
 * @param type Type of variable to cast the cell's value to.
 */
#define CELL_CAST(cell, type) ((type)*((type *)cell->value))

/**
 * A Forth stack cell type, which implicitly determines its size, how it's used,
 * and how it's displayed to the user.
 */
typedef enum cell_type_e {
	CELL_TYPE_INVALID = 0,
	CELL_TYPE_EMPTY = '!',
	CELL_TYPE_NUMBER = 'n'
} cell_type_t;

/**
 * A Forth cell.
 */
typedef struct cell_s {
	cell_type_t type;
	void* value;
	struct cell_s* next;
} cell_t;

/**
 * C type used to store numbers in our language implementation.
 */
typedef double fnum_t;

/**
 * Variable responsible for signaling the end of the stack.
 */
extern cell_t* empty_cell;

/**
 * Variable responsible for holding the data stack.
 */
extern cell_t* stack_top;

/* Initialization and destruction. */
void stack_init(void);
void stack_destroy(void);

/* Cell operations. */
cell_t* cell_create(cell_type_t type, void* value, cell_t* next);
cell_t* cell_create_num(fnum_t value);
void cell_free(cell_t* cell);
void cell_print(const cell_t* cell);

/* Stack operations. */
void stack_push(cell_t* cell);
cell_t* stack_pop(void);

/* Debugging */
void stack_dump(void);

#endif /* BAMBOO_FORTH_STACK_H */
