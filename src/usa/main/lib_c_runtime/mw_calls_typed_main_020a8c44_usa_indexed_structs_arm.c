/* The C library's memcpy, for areas that do not overlap. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define memcpy main_020a8c44_usa_indexed_structs
/* NAMES END */
char *memcpy(char *destination, char *source, unsigned int size) {
    char *to = destination;

    if (size) {
        do {
            *to++ = *source++;
        } while (--size);
    }
    return destination;
}
