/* The C library's memmove: copies from the end when the areas overlap in the
 * wrong way. */
extern "C" void *memmove(void *destination, const void *source, unsigned size) {
    if ((const unsigned char *)source >= (const unsigned char *)destination) {
        signed char *to = (signed char *)destination;
        const signed char *from = (const signed char *)source;
        if (size) {
            do {
                *to++ = *from++;
            } while (--size);
        }
    } else {
        const signed char *from = (const signed char *)source + size;
        signed char *to = (signed char *)destination + size;
        if (size) {
            do {
                *--to = *--from;
            } while (--size);
        }
    }
    return destination;
}
