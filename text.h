#ifndef TEXT_H
#define TEXT_H

// Contains structures and objects for the kjv text.

typedef struct {
    int book_id;
    int chapter;
    int verse;
    const char *text;
} BibleVerse;

typedef struct {
    int id;
    const char *name;
    const char *long_name;
    const char *abbreviation;
} BibleBook;

enum { NUM_BIBLE_BOOKS = 66 };

enum {NUM_VERSES = 31102};

extern const BibleBook books[NUM_BIBLE_BOOKS];
extern const BibleVerse verses[NUM_VERSES];
extern const char *INFO;

#endif