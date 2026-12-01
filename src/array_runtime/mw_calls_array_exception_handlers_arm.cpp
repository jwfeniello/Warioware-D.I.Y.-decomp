#pragma exceptions on

typedef void (*Destructor)(void *);
extern "C" void target_020b646c();

extern "C" void destroy_constructed_range(char *begin, char *end, unsigned size, Destructor destroy) {
    try {
        while (end > begin) {
            end -= size;
            destroy(end);
        }
    } catch (...) {
        target_020b646c();
    }
}

extern "C" void destroy_array(char *begin, unsigned count, unsigned size, Destructor destroy) {
    if (destroy) {
        char *end = begin + count * size;
        try {
            for (; count != 0; --count) {
                end -= size;
                destroy(end);
            }
        } catch (...) {
            target_020b646c();
        }
    }
}
