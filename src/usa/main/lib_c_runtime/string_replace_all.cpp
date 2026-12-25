#include "wwdiy/msl/basic_string.h"

/* basic_string<char>::assign: the whole text becomes [first, last). */
extern "C" String *StringReplaceAll(String *self, const char *first, const char *last, int) {
    return Thunk_StringReplaceRange(self, 0, self->Size(), first, last);
}
