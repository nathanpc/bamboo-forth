/**
 * strutils.c
 * A collection of string utility functions.
 *
 * @author Nathan Campos <hi@nathancampos.me>
 */

#include "strutils.h"

#include <string.h>
#include <ctype.h>

/**
 * Compares a case-insensitive string (stri) with an uppercase string (stru).
 *
 * @param stri Case-insensitive string to be compared with stru.
 * @param stru All uppercase string to be compared with stri.
 *
 * @return 0 if both string are equivalent, or non-zero value if they are
 *         different.
 */
int strucmp(const char* stri, const char* stru) {
	while (*stru) {
		int d = toupper((unsigned char)*stri) - *stru;
		if (d)
			return d;

		stri++; stru++;
	}

	return *stri;
}
