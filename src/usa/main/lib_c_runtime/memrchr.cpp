#include "wwdiy/nitro_libs.h"

/* The last byte with this value, or NULL; fwrite looks for line ends with it. */
extern "C" void *__memrchr(const void *data, int value, u32 size) {
    u8 wanted = (u8)value;
    const u8 *position = (const u8 *)data + size;

    if (size != 0) {
        do {
            if (*--position == wanted) {
                return (void *)position;
            }
        } while (--size);
    }
    return NULL;
}
