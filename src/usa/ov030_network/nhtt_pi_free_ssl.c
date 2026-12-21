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
