/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_SkipLineBuf ov030_0224740c_usa_ast
#define NHTTPi_SocRecv target_02247158
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Receives up to and with the end of the line. Returns how many characters
 * that were, or what the failed receive returned. */
int NHTTPi_SkipLineBuf(HttpRequest *request, int socket)
{
    int received;
    u32 i;
    int length;
    char last[4];              /* the last two characters, in turns */

    length = 0;
    i = 0;
    last[0] = '\0';
    last[1] = 0;
    while ((last[i & 1] != '\r') || (last[(i - 1) & 1] != '\n')) {
        received = NHTTPi_SocRecv(request, socket, last + (i & 1), 1, 0);
        if (received <= 0) {
            return received;
        }
        length = length + received;
        i = i + 1;
    }
    return length;
}
