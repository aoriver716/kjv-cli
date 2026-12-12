#ifndef PARSE_H
#define PARSE_H

// Contains functions and structures for parsing bible references.

#include "text.h"

// -----------------------------------------------------------------
// Navigation Functions
// Functions for navigating the bible text structures.
// All getters return NULL or -1 if the requested object is not found.
// -----------------------------------------------------------------

const BibleBook *get_book_by_id(int book_id);
int get_book_id_by_string(const char *string);
int get_verse_index(int book_id, int chapter, int verse);
int get_num_chapters_in_book(int book_id);
int get_num_verses_in_chapter(int book_id, int chapter);

// -----------------------------------------------------------------
// Smart Functions
// Functions that contain non-trivial logic.
// -----------------------------------------------------------------

// Special function to handle the various ways a book name can be represented in a string.
// Returns 1 if the string represents the book. 0 Otherwise.
int compare_string_to_book_object(const char *string, const BibleBook *book);

// -----------------------------------------------------------------
// Parsing Functions
// Functions for parsing strings into usable types.
// All parse functions should return the number of characters parsed, or 0 if parsing failed.
// All parse functions set the global parse_result variable.
// All parse functions should output the parsed value through a pointer parameter.
// All parse functions accept NULL pointers for output parameters, in which case the parsed value is not outputted.
// -----------------------------------------------------------------
#define PARSE_STRING parse_string
#define PARSE_ITER parse_iter
#define PARSE_RESULT parse_result

#define PARSE_STRING_PARAMETER \
    const char * const PARSE_STRING

#define PARSE_SET_OUTPUT_VAR(var, value) \
    if(var != NULL) { \
        *var = value; \
    }

#define PARSE_CONSUME_ON(condition) \
    while(condition) { \
        PARSE_ITER++; \
    }

#define PARSE_IGNORE_WHITESPACE() \
    PARSE_CONSUME_ON(isspace(*PARSE_ITER))

#define PARSE_INIT() \
    const char *PARSE_ITER = PARSE_STRING; \
    PARSE_IGNORE_WHITESPACE();

#define PARSE_RETURN_FAILURE() \
    PARSE_RESULT = 0; \
    return PARSE_RESULT;

#define PARSE_RETURN_SUCCESS() \
    PARSE_RESULT = PARSE_ITER - PARSE_STRING; \
    return PARSE_RESULT;

#define PARSE_REQUIRE(condition) \
    if(!(condition)) { \
        PARSE_RETURN_FAILURE(); \
    }

#define PARSE_NOFLAGS (0)
#define PARSE_NOADVANCE (1 << 0)
#define PARSE_NOFAIL (1 << 1)
#define PARSE_GET_FLAG(flags, flag) ((flags) & flag)

#define PARSE_SUBPARSE(function, ...) \
    (function(PARSE_ITER, __VA_ARGS__) && ((PARSE_ITER += PARSE_RESULT) || 1))

extern int PARSE_RESULT;

int parse_book_name(PARSE_STRING_PARAMETER, int *book_id);
int parse_number(PARSE_STRING_PARAMETER, int *number);
int parse_expected_character(PARSE_STRING_PARAMETER, char expected, char *character);
int parse_bible_reference(PARSE_STRING_PARAMETER, int *book_id, int *chapter, int *verse, int *is_range, int *end_book_id, int *end_chapter, int *end_verse);

#endif