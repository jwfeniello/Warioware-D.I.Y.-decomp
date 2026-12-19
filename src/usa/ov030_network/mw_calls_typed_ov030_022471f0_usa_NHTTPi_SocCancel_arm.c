/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_SocCancel ov030_022471f0_usa_NHTTPi_SocCancel
#define SOC_Shutdown target_0207a804
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Lets the thread's socket calls come back: nothing is sent or received on
 * this socket any more. */
void NHTTPi_SocCancel(HttpRequest *request, int socket)
{
    if (socket >= 0)
        SOC_Shutdown(socket, 2);
}
