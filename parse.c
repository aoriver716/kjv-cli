#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "parse.h"

int PARSE_RESULT;

const BibleBook *get_book_by_id(int book_id) {
    const BibleBook *book = &books[book_id - 1];
    return book->id == book_id ? book : NULL;
}

int get_verse_index(int book_id, int chapter, int verse) {
    // Search for a verse with the given book_id, chapter, and verse.
    for(int i = 0; i < NUM_VERSES; ++i) {
        const BibleVerse *bverse = &verses[i];
        if(bverse->book_id == book_id && bverse->chapter == chapter && bverse->verse == verse) {
            return i;
        }
    }
    return -1;
}

int get_book_id_by_string(const char *string) {
    // Search for a book with the given string.
    for(int i = 0; i < NUM_BIBLE_BOOKS; ++i) {
        const BibleBook *book = &books[i];
        if(compare_string_to_book_object(string, book)) {
            return book->id;
        }
    }
    return -1;
}

int get_num_chapters_in_book(int book_id) {
    int result = 0;

    // Find first verse in book.
    int i = get_verse_index(book_id, 1, 1);

    if(i < 0) return -1;

    // Number of chapters is the same as max chapter.
    while(verses[i].book_id == book_id && i < NUM_VERSES) {
        result = verses[i++].chapter;
    }

    return result;
}

int get_num_verses_in_chapter(int book_id, int chapter) {
    int result = 0;

    // Find first verse in chapter.
    int i = get_verse_index(book_id, chapter, 1);

    if(i < 0) return -1;

    // Number of verses is the same as the max verse.
    while(verses[i].book_id == book_id && verses[i].chapter == chapter && i < NUM_VERSES) {
        result = verses[i++].verse;
    }

    return result;
}

int book_alpha_walker(const char *book_name, const char *candidate) {
    const char *book_iter = book_name;
    const char *cand_iter = candidate;
    while(*book_iter != '\0' || *cand_iter != '\0') {
        if(isspace(*book_iter)) {
            book_iter++;
            continue;
        }
        if(isspace(*cand_iter)) {
            cand_iter++;
            continue;
        }
        if(isalpha(*book_iter)) {
            if(tolower(*book_iter) != tolower(*cand_iter)) {
                return *book_iter - *cand_iter;
            }
        }
        if(isdigit(*book_iter)) {
            if(*book_iter != *cand_iter) {
                return *book_iter - *cand_iter;
            }
        }
        book_iter++;
        cand_iter++;
    }
    return *book_iter - *cand_iter;
}

int compare_string_to_book_object(const char *string, const BibleBook *book) {
    // Compare the string to the book name and abbreviation.
    // TODO: Handle roman and arabic numerals.
    // TODO: Handle potential alternate book names and abbreviations.

    if(book_alpha_walker(book->name, string) == 0 || book_alpha_walker(book->abbreviation, string) == 0) {
        return 1;
    }
    return 0;
}

int parse_book_name(PARSE_STRING_PARAMETER, int *book_id) {
    PARSE_INIT();

    // Consume initial arabic numerals.
    // Some books begin with a number (e.g. 1 Samuel).
    PARSE_CONSUME_ON(isdigit(*PARSE_ITER));

    // Consume up to the next non-whitespace, non-alphabetic character.
    PARSE_CONSUME_ON(isalpha(*PARSE_ITER) || isspace(*PARSE_ITER));

    // Copy the consumed string to a temp isolated buffer.
    char *temp = malloc(PARSE_ITER - PARSE_STRING + 1);
    strncpy(temp, PARSE_STRING, PARSE_ITER - PARSE_STRING);
    temp[PARSE_ITER - PARSE_STRING] = '\0';

    // Check if the book name is valid.
    int result_id = get_book_id_by_string(temp);

    // Free the temporary buffer.
    free(temp);

    // If the book name is invalid, return 0 to indicate failure.
    PARSE_REQUIRE(result_id >= 0);

    PARSE_SET_OUTPUT_VAR(book_id, result_id);

    PARSE_RETURN_SUCCESS();
}

int parse_number(PARSE_STRING_PARAMETER, int *number) {
    PARSE_INIT();

    // Check if the string is empty or does not start with a digit.
    PARSE_REQUIRE(*PARSE_ITER != '\0' && isdigit(*PARSE_ITER));

    // Consume digits to parse the number.
    PARSE_CONSUME_ON(isdigit(*PARSE_ITER));

    // Convert the substring to an integer.
    int result = atoi(PARSE_STRING);

    // Set outputs and return length.
    PARSE_SET_OUTPUT_VAR(number, result);
    PARSE_RETURN_SUCCESS();
}

int parse_expected_character(PARSE_STRING_PARAMETER, char expected, char *character) {
    PARSE_INIT();

    // Check if the next character matches the expected character.
    PARSE_REQUIRE(*PARSE_ITER == expected);
    PARSE_ITER++;

    // If the character matches, output it and return the number of characters parsed.
    PARSE_SET_OUTPUT_VAR(character, expected);
    PARSE_RETURN_SUCCESS();
}

int parse_bible_reference(PARSE_STRING_PARAMETER, int *book_id, int *chapter, int *verse, int *is_range, int *end_book_id, int *end_chapter, int *end_verse) {
    PARSE_INIT();

    // Reference can be of the following forms:
    //   A) Book
    //   B) Book Chapter
    //   C) Book Chapter:Verse
    // A and B are both technically "ranges" although no dash is present.
    // Ranges spanning books are unlikely but supported.
    //   D) Book1-Book2
    //   E) Book1-Book2 Chapter
    //   F) Book1-Book2 Chapter:verse
    // Next, we have more likely possibilities.
    //   G) Book Chapter1-Chapter2
    //   H) Book Chapter1-Chapter2:Verse
    //   I) Book Chapter1:Verse1-Chapter2:Verse2
    //   J) Book Chapter:Verse1-Verse2

    // Since some values will not be found, initialize all values to -1.
    int temp_book_id = -1;
    int temp_chapter = -1;
    int temp_verse = -1;
    int temp_end_book_id = -1;
    int temp_end_chapter = -1;
    int temp_end_verse = -1;

    // Assume no range.
    PARSE_SET_OUTPUT_VAR(is_range, 0);

    // Reference must start with book name.
    PARSE_REQUIRE(PARSE_SUBPARSE(parse_book_name, &temp_book_id));

    // A chapter might follow.
    PARSE_SUBPARSE(parse_number, &temp_chapter);

    // If a chapter was found, then a verse may follow.
    if(temp_chapter >= 0) {
        char colon = '\0';
        PARSE_SUBPARSE(parse_expected_character, ':', &colon);
        PARSE_SUBPARSE(parse_number, &temp_verse);

        // Fail if a colon was found but no verse.
        PARSE_REQUIRE(colon != ':' || temp_verse >= 0)
    }

    // Check if there is a range.
    PARSE_SUBPARSE(parse_expected_character, '-', NULL);

    // If not, return what we already have.
    if(!PARSE_RESULT) {
        PARSE_RETURN_SUCCESS();
    }

    PARSE_SET_OUTPUT_VAR(is_range, 1);

    // Range portion may begin with a book name.
    PARSE_SUBPARSE(parse_book_name, &temp_end_book_id);

    // Check if there is a number. We don't yet know if it is a verse or chapter.
    int temp;
    PARSE_SUBPARSE(parse_number, &temp);

    // It is a verse if the ref is of the form Book Chapter:Verse-temp.
    if(temp_chapter >= 0 && temp_verse >= 0 && temp_end_book_id < 0) {
        PARSE_SET_OUTPUT_VAR(&temp_end_verse, temp);

        // In this case, the ref is fully formed.
        PARSE_RETURN_SUCCESS();
    }

    // Otherwise, it is a chapter.
    PARSE_SET_OUTPUT_VAR(&temp_end_chapter, temp);

    // Check for a verse.
    char end_colon = '\0';
    PARSE_SUBPARSE(parse_expected_character, ':', &end_colon);
    PARSE_SUBPARSE(parse_number, &temp_end_verse);

    // Fail if a colon was found but no verse.
    PARSE_REQUIRE(end_colon != ':' || temp_end_verse >= 0)

    PARSE_SET_OUTPUT_VAR(book_id, temp_book_id);
    PARSE_SET_OUTPUT_VAR(chapter, temp_chapter);
    PARSE_SET_OUTPUT_VAR(verse, temp_verse);
    PARSE_SET_OUTPUT_VAR(end_book_id, temp_end_book_id);
    PARSE_SET_OUTPUT_VAR(end_chapter, temp_end_chapter);
    PARSE_SET_OUTPUT_VAR(end_verse, temp_end_verse);

    PARSE_RETURN_SUCCESS();
}
