#pragma exceptions on

typedef void (*ElementFunction)(void *);
extern "C" void target_020b5f14(char *begin, char *end, unsigned size, ElementFunction destructor);

extern "C" void main_020b5f70_usa_array_runtime(char *storage, unsigned count, unsigned size,
                                               ElementFunction constructor, ElementFunction destructor) {
    if (!constructor)
        return;

    if (destructor) {
        char *current = storage;
        try {
            for (; count != 0; --count) {
                constructor(current);
                current += size;
            }
        } catch (...) {
            target_020b5f14(storage, current, size, destructor);
            throw;
        }
    } else {
        for (; count != 0; --count) {
            constructor(storage);
            storage += size;
        }
    }
}
