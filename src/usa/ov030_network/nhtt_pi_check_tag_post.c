#include "wwdiy/dwc_move.h"

#define BOUNDARY ((HttpRequest *)request)->boundary

/* Makes sure the boundary of a multipart post does not occur in `value`:
 * counts its last characters on until it does not. Returns 0 when every
 * boundary occurs. (`request` is a HttpRequest; with that type the registers
 * differ.) */
int NHTTPi_checkTagPost(void *request, const char *value, int length)
{
    int index;
    s8 character;
    const s8 *first;
    s8 *place;

    if (NHTTPi_memfind(value, length, BOUNDARY + 2, HTTP_BOUNDARY_LENGTH - 2) < 0) {
        return 1;
    }
    first = &str_t9Sf4yfjf1RtvDu3AA[HTTP_BOUNDARY_LENGTH - 1];
    index = HTTP_BOUNDARY_LENGTH - 1;
    do {
        place = request + index;
        character = place[0x44]; /* BOUNDARY[index] */
        for (;;) {
            character = incAscii((u8)character);
            place[0x44] = character;
            if (character == *first) {
                break;
            }
            if (NHTTPi_memfind(value, length, BOUNDARY + 2, HTTP_BOUNDARY_LENGTH - 2) < 0) {
                return 1;
            }
        }
        index -= 1;
        first -= 1;
    } while (index >= 2);
    return 0;
}
