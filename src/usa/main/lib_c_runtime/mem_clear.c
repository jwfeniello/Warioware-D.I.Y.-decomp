/* Sets `size` bytes to 0; NULL is allowed. The game's constructors call it for
 * "new X()". */
void *MemClear(signed char *destination, int size) {
    signed char *position = destination;

    if (destination != 0 && size != 0) {
        do {
            *position = 0;
            position++;
            size--;
        } while (size != 0);
    }
    return destination;
}
