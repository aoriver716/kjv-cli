#include <stdio.h>

#include "tests.h"

#include "text.h"
#include "parse.h"

TEST_TARGET(KJVTests);

TEST_SUITE(TextTests);
TEST_SUITE(ParseTests);

TEST_CASE(TextTests, BookNames) {
    EXPECT_EQ_INT(get_book_id_by_string("Genesis"), 1);
    EXPECT_EQ_INT(get_book_id_by_string("Exodus"), 2);
    EXPECT_EQ_INT(get_book_id_by_string("Leviticus"), 3);
    EXPECT_EQ_INT(get_book_id_by_string("Numbers"), 4);
    EXPECT_EQ_INT(get_book_id_by_string("Deuteronomy"), 5);
    EXPECT_EQ_INT(get_book_id_by_string("Joshua"), 6);
    EXPECT_EQ_INT(get_book_id_by_string("Judges"), 7);
    EXPECT_EQ_INT(get_book_id_by_string("Ruth"), 8);
    EXPECT_EQ_INT(get_book_id_by_string("1 Samuel"), 9);
    EXPECT_EQ_INT(get_book_id_by_string("2 Samuel"), 10);
    EXPECT_EQ_INT(get_book_id_by_string("1 Kings"), 11);
    EXPECT_EQ_INT(get_book_id_by_string("2 Kings"), 12);
    EXPECT_EQ_INT(get_book_id_by_string("1 Chronicles"), 13);
    EXPECT_EQ_INT(get_book_id_by_string("2 Chronicles"), 14);
    EXPECT_EQ_INT(get_book_id_by_string("Ezra"), 15);
    EXPECT_EQ_INT(get_book_id_by_string("Nehemiah"), 16);
    EXPECT_EQ_INT(get_book_id_by_string("Esther"), 17);
    EXPECT_EQ_INT(get_book_id_by_string("Job"), 18);
    EXPECT_EQ_INT(get_book_id_by_string("Psalm"), 19);
    EXPECT_EQ_INT(get_book_id_by_string("Proverbs"), 20);
    EXPECT_EQ_INT(get_book_id_by_string("Ecclesiastes"), 21);
    EXPECT_EQ_INT(get_book_id_by_string("Song of Solomon"), 22);
    EXPECT_EQ_INT(get_book_id_by_string("Isaiah"), 23);
    EXPECT_EQ_INT(get_book_id_by_string("Jeremiah"), 24);
    EXPECT_EQ_INT(get_book_id_by_string("Lamentations"), 25);
    EXPECT_EQ_INT(get_book_id_by_string("Ezekiel"), 26);
    EXPECT_EQ_INT(get_book_id_by_string("Daniel"), 27);
    EXPECT_EQ_INT(get_book_id_by_string("Hosea"), 28);
    EXPECT_EQ_INT(get_book_id_by_string("Joel"), 29);
    EXPECT_EQ_INT(get_book_id_by_string("Amos"), 30);
    EXPECT_EQ_INT(get_book_id_by_string("Obadiah"), 31);
    EXPECT_EQ_INT(get_book_id_by_string("Jonah"), 32);
    EXPECT_EQ_INT(get_book_id_by_string("Micah"), 33);
    EXPECT_EQ_INT(get_book_id_by_string("Nahum"), 34);
    EXPECT_EQ_INT(get_book_id_by_string("Habakkuk"), 35);
    EXPECT_EQ_INT(get_book_id_by_string("Zephaniah"), 36);
    EXPECT_EQ_INT(get_book_id_by_string("Haggai"), 37);
    EXPECT_EQ_INT(get_book_id_by_string("Zechariah"), 38);
    EXPECT_EQ_INT(get_book_id_by_string("Malachi"), 39);
    EXPECT_EQ_INT(get_book_id_by_string("Matthew"), 40);
    EXPECT_EQ_INT(get_book_id_by_string("Mark"), 41);
    EXPECT_EQ_INT(get_book_id_by_string("Luke"), 42);
    EXPECT_EQ_INT(get_book_id_by_string("John"), 43);
    EXPECT_EQ_INT(get_book_id_by_string("Acts"), 44);
    EXPECT_EQ_INT(get_book_id_by_string("Romans"), 45);
    EXPECT_EQ_INT(get_book_id_by_string("1 Corinthians"), 46);
    EXPECT_EQ_INT(get_book_id_by_string("2 Corinthians"), 47);
    EXPECT_EQ_INT(get_book_id_by_string("Galatians"), 48);
    EXPECT_EQ_INT(get_book_id_by_string("Ephesians"), 49);
    EXPECT_EQ_INT(get_book_id_by_string("Philippians"), 50);
    EXPECT_EQ_INT(get_book_id_by_string("Colossians"), 51);
    EXPECT_EQ_INT(get_book_id_by_string("1 Thessalonians"), 52);
    EXPECT_EQ_INT(get_book_id_by_string("2 Thessalonians"), 53);
    EXPECT_EQ_INT(get_book_id_by_string("1 Timothy"), 54);
    EXPECT_EQ_INT(get_book_id_by_string("2 Timothy"), 55);
    EXPECT_EQ_INT(get_book_id_by_string("Titus"), 56);
    EXPECT_EQ_INT(get_book_id_by_string("Philemon"), 57);
    EXPECT_EQ_INT(get_book_id_by_string("Hebrews"), 58);
    EXPECT_EQ_INT(get_book_id_by_string("James"), 59);
    EXPECT_EQ_INT(get_book_id_by_string("1 Peter"), 60);
    EXPECT_EQ_INT(get_book_id_by_string("2 Peter"), 61);
    EXPECT_EQ_INT(get_book_id_by_string("1 John"), 62);
    EXPECT_EQ_INT(get_book_id_by_string("2 John"), 63);
    EXPECT_EQ_INT(get_book_id_by_string("3 John"), 64);
    EXPECT_EQ_INT(get_book_id_by_string("Jude"), 65);
    EXPECT_EQ_INT(get_book_id_by_string("Revelation"), 66);

    return 0;
}

TEST_CASE(TextTests, TextFidelity) {
    FILE *kjv_txt;
    kjv_txt = fopen("kjv.txt", "r");
    char file_line[1024];
    int verse_index = 0;
    while(fgets(file_line, 1024, kjv_txt)) {
        // Strip trailing whitespace.
        file_line[strcspn(file_line, "\r\n")] = '\0';
        
        // Skip first two lines of the file.
        if(strcmp(file_line, "KJV") == 0 || strcmp(file_line, INFO) == 0 || strcmp(file_line, "") == 0)
            continue;

        // Check if the line read from the file matches what is stored internally.
        const BibleVerse *verse = verses + verse_index;
        const BibleBook *book = get_book_by_id(verse->book_id);
        char text_data_formatted[1024];
        sprintf(text_data_formatted, "%s %d:%d\t%s", book->name, verse->chapter, verse->verse, verse->text);

        EXPECT_EQ_STR(text_data_formatted, file_line);

        verse_index++;
    }
}

TEST_CASE(ParseTests, TestParsing) {
    int book_id = -1;
    EXPECT_EQ_INT(parse_book_name("Genesis", &book_id), 7);
    EXPECT_EQ_INT(book_id, 1);
    EXPECT_EQ_INT(parse_book_name("Exodus", &book_id), 6);
    EXPECT_EQ_INT(book_id, 2);

    EXPECT_EQ_INT(parse_expected_character(":", ':', NULL), 1);
    EXPECT_EQ_INT(parse_expected_character("", ':', NULL), 0);
    EXPECT_EQ_INT(parse_expected_character("1234", ':', NULL), 0);

    EXPECT_EQ_INT(parse_number("1234", NULL), 4);
    EXPECT_EQ_INT(parse_number("", NULL), 0);
    EXPECT_EQ_INT(parse_number("asdf", NULL), 0);

    EXPECT_EQ_INT(parse_bible_reference("1 Kings 5:12-18", NULL, NULL, NULL, NULL, NULL, NULL, NULL), 15);
    EXPECT_EQ_INT(parse_bible_reference("John 3:16", NULL, NULL, NULL, NULL, NULL, NULL, NULL), 9);
    EXPECT_EQ_INT(parse_bible_reference("Yo mom", NULL, NULL, NULL, NULL, NULL, NULL, NULL), 0);
    EXPECT_EQ_INT(parse_bible_reference("John is cool", NULL, NULL, NULL, NULL, NULL, NULL, NULL), 0);
    EXPECT_EQ_INT(parse_bible_reference("2 Opinions 5:16", NULL, NULL, NULL, NULL, NULL, NULL, NULL), 0);
    
    return 0;
}