/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_FreeSSL ov030_02247498_usa_implicit_call_values
#define gNhttpFree target_02255858
/* NAMES END */
#include "wwdiy/dwc_move.h"

void NHTTPi_FreeSSL(HttpSsl *ssl)
{
    if (ssl == 0) {
        return;
    }
    if (ssl->host != 0) {
        gNhttpFree(ssl->host);
    }
    gNhttpFree(ssl);
}
