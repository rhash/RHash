/* file_mask.c - matching file against a list of file masks */
#include "file_mask.h"
#include "file.h"
#include <stdlib.h>
#include <string.h>

/**
 * Convert the given string to lower-case then put it into
 * the specified array of 'file masks'.
 *
 * @param arr array of file masks
 * @param mask a string to add
 */
static void file_mask_add(file_mask_array* vect, const char* mask)
{
	rsh_vector_add_ptr(vect, str_tolower(mask));
}

/**
 * Construct array from a comma-separated list of strings.
 *
 * @param comma_separated_list the comma-separated list of strings
 * @return constructed array
 */
file_mask_array* file_mask_new_from_list(const char* comma_separated_list)
{
	file_mask_array* vect = file_mask_new();
	file_mask_add_list(vect, comma_separated_list);
	return vect;
}

/**
 * Split the given string by comma and put the parts into array.
 *
 * @param vect the array to put the parsed elements to
 * @param comma_separated_list the string to split
 */
void file_mask_add_list(file_mask_array* vect, const char* comma_separated_list)
{
	char* buf;
	char* cur;
	char* next;
	if (!comma_separated_list || !*comma_separated_list) {
		return;
	}
	buf = rsh_strdup(comma_separated_list);
	for (cur = buf; cur && *cur; cur = next) {
		next = strchr(cur, ',');
		if (next) *(next++) = '\0';
		if (*cur != '\0') file_mask_add(vect, cur);
	}
	free(buf);
}

/* Match a wildcard pattern against a string. */
static int wildcard_match(const char* wildcard, const char* str)
{
	const char* star_wildcard = NULL; /* position of the last '*' in the wildcard */
	const char* star_str = NULL; /* string position matched so far by that '*' */

	while (*str) {
		if (*wildcard == '?' || *wildcard == *str) {
			wildcard++;
			str++;
		} else if (*wildcard == '*') {
			/* remember the '*' position, assume it matches zero chars for now */
			star_wildcard = wildcard++;
			star_str = str;
		} else if (star_wildcard) {
			/* backtrack: let the last '*' consume one more byte of the string */
			wildcard = star_wildcard + 1;
			str = ++star_str;
		} else {
			return 0;
		}
	}
	while (*wildcard == '*') wildcard++; /* a trailing '*' matches the empty string */
	return *wildcard == '\0';
}

/**
 * Match a file path against a list of wildcards.
 * Usually used to match a filename against list of file extensions.
 *
 * @param vect the array of wildcards
 * @param file the file path to match
 * @return 1 if matched, 0 otherwise
 */
int file_mask_match(file_mask_array* vect, struct file_t* file)
{
	size_t i;
	char* lower_filepath;
	const char* name = file_get_print_path(file, FPathUtf8 | FPathBaseName);
	if (!name)
		return 0;
	/* empty file_mask_array must match any filename  */
	if (!vect || vect->size == 0)
		return 1;
	/* get a lowercase name version to ignore case when matching */
	lower_filepath = str_tolower(name);

	for (i = 0; i < vect->size; i++) {
		const char* wildcard = (const char*)vect->array[i];
		if (wildcard_match(wildcard, lower_filepath)) {
			free(lower_filepath);
			return 1; /* matched */
		}
	}
	free(lower_filepath);
	return 0;
}
