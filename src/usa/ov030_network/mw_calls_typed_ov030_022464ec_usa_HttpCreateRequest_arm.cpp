/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTP_CreateRequest ov030_022464ec_usa_HttpCreateRequest
#define gNhttpError target_02255850
#define gNhttpAlloc target_02255854
#define gNhttpFree target_02255858
#define NHTTPi_memclr target_0224728c
#define NHTTPi_memcpy target_022472a0
#define NHTTPi_strnicmp target_02247218
#define NHTTPi_strToHex target_022489cc
#define NHTTPi_strlen target_02247280
#define str_http_02251ed4 target_02251ed4
#define str_https_02251edc target_02251edc
#define NHTTPi_strtonum target_02248c8c
#define str_t9Sf4yfjf1RtvDu3AA target_0224f010
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* Creates a request for `url` (http:// or https://), whose answer goes into
 * `buffer`. Unpacks the %XX of the host, finds the port and the path, and
 * prepares SSL for https. Returns 0 when the URL is wrong or memory is
 * short; gNhttpError then tells which. */
extern "C" HttpRequest *NHTTP_CreateRequest(char *url, int method, void *buffer, int size,
                                            HttpCallback callback, void *param)
{
    int path;
    int i;
    int prefix;
    int count;
    int length;
    int out;
    char *host;
    HttpRequest *request;
    int escape;
    request = 0;
    if (method != NHTTP_GET && method != NHTTP_POST && method != NHTTP_HEAD) {
        gNhttpError = NHTTP_ERROR_PARAMETER;
        goto fail;
    }
    if (!size) {
        gNhttpError = NHTTP_ERROR_PARAMETER;
        goto fail;
    }
    request = (HttpRequest *)gNhttpAlloc(sizeof(HttpRequest), 4);
    if (!request) {
        gNhttpError = NHTTP_ERROR_MEMORY;
        goto fail;
    }
    NHTTPi_memclr(request, sizeof(HttpRequest));
    request->response = (HttpResponse *)gNhttpAlloc(sizeof(HttpResponse), 4);
    if (!request->response) {
        gNhttpError = NHTTP_ERROR_MEMORY;
        goto fail;
    }
    NHTTPi_memclr(request->response, sizeof(HttpResponse));
    request->response->buffer = (char *)buffer;
    request->response->bufferSize = size;
    {
        length = NHTTPi_strlen(url);
        if (length <= 7) {
            gNhttpError = NHTTP_ERROR_ADDRESS;
            goto fail;
        }
        prefix = 7;
        request->port = 80;
        if (NHTTPi_strnicmp(url, str_http_02251ed4, 7)) {
            if (NHTTPi_strnicmp(url, str_https_02251edc, 8)) {
                gNhttpError = NHTTP_ERROR_ADDRESS;
                goto fail;
            }
            request->https = 1;
            request->port = 443;
            prefix = 8;
        }
        length -= prefix;
        host = url + prefix;
        if (length <= 0) {
            gNhttpError = NHTTP_ERROR_ADDRESS;
            goto fail;
        }
        /* Count the %XX of the host. */
        i = 0;
        count = 0;
        escape = 0;
        for (; i < length && host[i] != '/'; i++) {
            if (escape == 2)
                escape--;
            else if (escape == 1) {
                signed char character = NHTTPi_strToHex(host + (i - 1), 2);
                --escape;
                if (character < 0) {
                    gNhttpError = NHTTP_ERROR_ADDRESS;
                    goto fail;
                }
                if (character == '/') {
                    --count;
                    break;
                }
            } else if (host[i] == '%') {
                escape = 2;
                count++;
            }
        }
        if (escape) {
            gNhttpError = NHTTP_ERROR_ADDRESS;
            goto fail;
        }
        request->url = (char *)gNhttpAlloc(prefix + length - count * 2 + 1, 4);
        if (!request->url) {
            gNhttpError = NHTTP_ERROR_MEMORY;
            goto fail;
        }
        /* Copy the URL with the host unpacked. */
        NHTTPi_memcpy(request->url, url, prefix);
        i = 0;
        out = 0;
        escape = 0;
        path = 0;
        for (; i < length; i++) {
            if (escape == 2)
                --escape;
            else if (escape == 1) {
                signed char character = NHTTPi_strToHex(host + (i - 1), 2);
                (request->url + prefix)[out - 1] = character;
                --escape;
                if (character == '/')
                    path = 1;
            } else {
                char character = host[i];
                if (character == '/')
                    path = 1;
                if (!path && character == '%')
                    escape = 2;
                else
                    (request->url + prefix)[out] = character;
                out++;
            }
        }
        request->url[prefix + out] = 0;
        /* Find the end of the host, the port and the path. */
        char *text = request->url + prefix;
        for (i = 0; i < out; i++) {
            if (text[i] == '/' || text[i] == ':') {
                request->hostEnd = i + prefix;
                break;
            }
        }
        if (i == out) {
            request->pathStart = request->hostEnd = i + prefix;
        } else if (text[i] == '/')
            request->pathStart = request->hostEnd;
        else if (text[i] == ':') {
            for (; i < out; i++)
                if (text[i] == '/') {
                    request->pathStart = i + prefix;
                    break;
                }
            if (i == out)
                request->pathStart = i + prefix;
            else {
                int start = request->hostEnd + 1;
                int port = NHTTPi_strtonum(request->url + start, request->pathStart - start);
                if (port < 0)
                    port = request->port;
                else if (port > 65535) {
                    gNhttpError = NHTTP_ERROR_ADDRESS;
                    goto fail;
                }
                request->port = (u16)port;
            }
        }
        if (request->https) {
            int hostLength = request->hostEnd - prefix;
            request->ssl = (HttpSsl *)gNhttpAlloc(sizeof(HttpSsl), 4);
            if (!request->ssl) {
                gNhttpError = NHTTP_ERROR_MEMORY;
                goto fail;
            }
            NHTTPi_memclr(request->ssl, sizeof(HttpSsl));
            request->ssl->host = (char *)gNhttpAlloc(hostLength + 1, 4);
            if (!request->ssl->host) {
                gNhttpError = NHTTP_ERROR_MEMORY;
                goto fail;
            }
            NHTTPi_memcpy(request->ssl->host, request->url + prefix, hostLength);
            request->ssl->host[hostLength] = 0;
        }
        NHTTPi_memcpy(request->boundary, str_t9Sf4yfjf1RtvDu3AA, HTTP_BOUNDARY_LENGTH);
        request->param = param;
        request->method = method;
        request->callback = callback;
        return request;
    }
fail:
    if (request) {
        if (request->ssl) {
            if (request->ssl->host)
                gNhttpFree(request->ssl->host);
            gNhttpFree(request->ssl);
        }
        if (request->url)
            gNhttpFree(request->url);
        if (request->response)
            gNhttpFree(request->response);
        gNhttpFree(request);
    }
    return 0;
}
