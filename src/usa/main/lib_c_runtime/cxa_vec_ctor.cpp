#pragma exceptions on

typedef void (*ElementFunction)(void *element);
extern "C" void DestroyConstructedRange(char *begin, char *end, unsigned size, ElementFunction destructor);

/* Runs the constructor for every element of an array. When one throws, the
 * elements made so far are destroyed. */
extern "C" void __cxa_vec_ctor(char *array, unsigned count, unsigned size, ElementFunction constructor,
                               ElementFunction destructor) {
    if (!constructor) {
        return;
    }
    if (destructor) {
        char *current = array;
        try {
            for (; count != 0; --count) {
                constructor(current);
                current += size;
            }
        } catch (...) {
            DestroyConstructedRange(array, current, size, destructor);
            throw;
        }
    } else {
        for (; count != 0; --count) {
            constructor(array);
            array += size;
        }
    }
}
