#include <stdio.h>
#include <string.h>

#include "text.h"
#include "parse.h"

typedef struct {
    int output_range;
    int output_verse_numbers;
    int verse_by_verse;
} OutputOptions;

const OutputOptions DEFAULT_OUTPUT_OPTIONS = {1, 1, 1};

void print_nominal_range(int start, int end, OutputOptions *options) {
    const BibleVerse *start_verse = &verses[start - 1];
    const BibleVerse *end_verse = &verses[end - 1];
    const BibleBook *start_book = get_book_by_id(start_verse->book_id);
    const BibleBook *end_book = get_book_by_id(end_verse->book_id);
    printf("%s %d:%d", start_book->abbreviation, start_verse->chapter, start_verse->verse);
    if(start_book->id != end_book->id) {
        printf(" - %s %d:%d", end_book->abbreviation, end_verse->chapter, end_verse->verse);
    } else if(start_verse->chapter != end_verse->chapter) {
        printf(" - %d:%d", end_verse->chapter, end_verse->verse);
    } else {
        printf("-%d", end_verse->verse);
    }
    printf("\n");
}

void print_verse_text_range(int start, int end, OutputOptions *options) {
    if(options->output_range) {
        print_nominal_range(start, end, options);
    }

    int book_range = verses[end - 1].book_id - verses[start - 1].book_id;
    int current_book_id = -1;
    int current_chapter_id = -1;
    for(int i = start - 1; i < end; i++) {
        const BibleVerse *verse = &verses[i];
        if(options->output_verse_numbers) {
            if(current_book_id != verse->book_id && book_range > 0) {
                current_book_id = verse->book_id;
                current_chapter_id = -1;
                printf("%s \n", get_book_by_id(verse->book_id)->name);
            } else if(current_chapter_id != verse->chapter) {
                current_chapter_id = verse->chapter;
                printf("[%d]\n", verse->chapter);
            } else {
                (i > start - 1) ? printf(" ") : 0;
                printf("%d. ", verses[i].verse);
            }
        }
        printf("%s\n", verses[i].text);
    }
}

int main(int argc, char *argv[]) {
    OutputOptions options = DEFAULT_OUTPUT_OPTIONS;
    printf("%s\n", INFO);
    print_verse_text_range(100, 150, &options);
    return 0;
}