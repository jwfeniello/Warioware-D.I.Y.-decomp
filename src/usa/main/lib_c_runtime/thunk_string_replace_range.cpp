#include "wwdiy/msl/basic_string.h"

/* basic_string<char>::replace for any iterators: picks the version that can
 * go over the new characters more than once. */
extern "C" String *Thunk_StringReplaceRange(String *self, u32 position, u32 count, const char *first, const char *last,
                                            int) {
    std::forward_iterator_tag kind;
    return StringReplaceRange(self, position, count, first, last, kind);
}
