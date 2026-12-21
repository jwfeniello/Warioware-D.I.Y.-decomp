#include "wwdiy/dwc_move.h"

/* Lets the thread's socket calls come back: nothing is sent or received on
 * this socket any more. */
void NHTTPi_SocCancel(HttpRequest *request, int socket)
{
    if (socket >= 0)
        SOC_Shutdown(socket, 2);
}
