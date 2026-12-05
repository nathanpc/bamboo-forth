/**
 * dict.h
 * Bamboo's word dictionary and dictionary entries management.
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#ifndef BAMBOO_FORTH_DICT_H
#define BAMBOO_FORTH_DICT_H

#include <stdint.h>

/**
 * C function dictionary entry declaration flag.
 */
#define DICT_ENTRY_CFUNC (1)

/**
 * Dictionary end entry flag.
 */
#define DICT_ENTRY_END (0xFF)

/**
 * Built-in word function declaration prototype.
 */
typedef void (*cfunc_def)(void);

/**
 * Dictionary word entry object.
 */
typedef struct dict_entry_s {
	uint8_t flags;
	char* word;
	union func_u {
		cfunc_def c;
		struct dict_entry_s* interp;
	} func;
} dict_entry_t;

/**
 * User-defined word dictionary.
 */
extern dict_entry_t* user_dict;

/**
 * Built-in word dictionary.
 */
extern dict_entry_t builtin_dict[];

/* Dictionary operations */
dict_entry_t* dict_find(const char* word);
int word_exec(const dict_entry_t* word);

#endif /* BAMBOO_FORTH_DICT_H */
