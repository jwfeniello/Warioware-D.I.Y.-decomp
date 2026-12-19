/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_resolveHostname ov030_02246ca0_usa_ResolveHostname
#define SOC_InetAtoN target_0207ac6c
#define SOCL_Resolve target_0207a228
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The address of the request's host, 0 when nobody knows it. The host is cut
 * off in the URL for as long as it takes (for good when it is unknown). */
extern "C" u32 NHTTPi_resolveHostname(HttpRequest *request)
{
    char *url = request->url;
    int end = request->hostEnd;
    char old = url[end];
    url[end] = 0;
    char *base = request->url;
    int skip = request->https ? 8 : 7;
    u32 address, parsed;
    if (SOC_InetAtoN(base + skip, &parsed))
        address = parsed;
    else {
        u32 found = SOCL_Resolve(base + skip);
        if (!found)
            return 0;
        address = ((found >> 24) & 255) | ((found >> 8) & 0xff00) | ((found << 8) & 0xff0000) |
                  ((found << 24) & 0xff000000);
    }
    request->url[request->hostEnd] = old;
    return address;
}
