#ifndef DEFINES_H
#define DEFINES_H

enum exit_codes
{
    OK_EXIT_CODE,
    INVALID_ARGS_EXIT_CODE,
    FILE_NOT_FOUND_EXIT_CODE,
    INVALID_DATA_EXIT_CODE,
    TABLE_OVERFLOW_EXIT_CODE,
    INVALID_MENU_TASK_EXIT_CODE,
    ADD_RECORD_OVERFLOW_EXIT_CODE,
    INVALID_ADDED_RECORD_EXIT_CODE,
    INVALID_AUTHOR_TO_FIND_EXIT_CODE,
    INVALID_FIELD_TO_DELETE_EXIT_CODE
};

enum lims
{
    NAME_LEN = 20,
    LINE_LEN = 150,
    BOOKS_CNT = 1000
};

typedef char name_t[NAME_LEN + 1];

enum country_type
{
    DOMESTIC,
    TRANSLATED
};

enum art_types
{
    NOVEL,
    PLAY,
    POETRY
};

enum child_book_type
{
    VERSE,
    FAIRY_TALES
};

enum book_type
{
    TECH_BOOK,
    ART_BOOK,
    CHILD_BOOK
};

enum tables
{
    TABLE,
    KEY_TABLE,
    MEASURE_TABLE
};

typedef struct
{
    name_t industry;
    int country;
    int year;
} teсh_attrs_t;

typedef struct
{
    int art_type;
} art_attrs_t;

typedef struct
{
    int age_restriction;
    int type;
} child_books_attrs_t;

typedef struct
{
    name_t author;
    name_t name;
    name_t publisher;
    int pages;
    int type;
    union
    {
        teсh_attrs_t tech_attrs;
        art_attrs_t art_attrs;
        child_books_attrs_t child_attrs;

    } book_attrs;
} record_t;

typedef struct
{
    int pos;
    name_t author;
} key_record_t;

#endif
