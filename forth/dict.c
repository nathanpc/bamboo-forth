/**
 * dict.c
 * Bamboo's word dictionary and dictionary entries management.
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#include "dict.h"

#include <stdlib.h>
#include <string.h>

#include "builtins.h"
#include "../utils/strutils.h"

/* Built-in word dictionary. */
dict_entry_t builtin_dict[] = {
	{ DICT_ENTRY_CFUNC, "+", {&bf_add} },
	{ DICT_ENTRY_END, NULL, {NULL} }
};

/**
 * Tries to find a word in the user and built-in dictionaries.
 *
 * @param word Case-insensitive word to be searched in our dictionaries.
 *
 * @return The dictionary entry found or NULL if none was found.
 */
dict_entry_t* dict_find(const char* word) {
	int i;
	dict_entry_t* entry = NULL;

	/* TODO: Search in user dictionary. */

	/* Search in built-in dictionary. */
	for (i = 0; builtin_dict[i].flags != DICT_ENTRY_END; i++) {
		if (!strucmp(word, builtin_dict[i].word))
			return &builtin_dict[i];
	}

	return NULL;
}

/**
 * Executes the code (C or interpreted) from a word.
 *
 * @param word Word to be executed. NULL will result in an error being thrown.
 *
 * @return 0 on success or an error code in case of an error.
 */
int word_exec(const dict_entry_t* word) {
	/* Return an error if the word doesn't exist. */
	if (word == NULL)
		return -1;

	/* Execute the C code or the interpreted code associated with the word. */
	if (word->flags & DICT_ENTRY_CFUNC) {
		word->func.c();
		return 0;
	} else {
		/* TODO: Implement interpreted code execution. */
		return 1;
	}
}
