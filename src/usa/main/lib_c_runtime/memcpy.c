/* The C library's memcpy, for areas that do not overlap. */
char *memcpy(char *destination, char *source, unsigned int size) {
    char *to = destination;

    if (size) {
        do {
            *to++ = *source++;
        } while (--size);
    }
    return destination;
}
