/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NHTTPi_CommThreadProc ov030_022475d4_usa_Function
#define gNhttpBuffer target_02256294
#define gNhttpTextLineEnd target_02251f28
#define NHTTPi_SocRecv target_02247158
#define gNhttpCurrent target_0225585c
#define NHTTPi_strlen target_02247280
#define NHTTPi_isRecvBufFull target_02246440
#define NHTTPi_lockReqList target_02245f6c
#define NHTTPi_unlockReqList target_02245f80
#define NHTTPi_SocClose target_02247090
#define NHTTPi_PushClosedSocket target_022474d4
#define NHTTPi_strToInt target_02248ab4
#define NHTTPi_getHeaderValue target_02246db0
#define SOC_Poll target_0207ad60
#define gNhttpClosedRing target_0225624c
#define gNhttpFree target_02255858
#define NHTTPi_getUrlEncodedSize target_022488d4
#define NHTTPi_encodeUrlChar target_0224893c
#define gNhttpAlloc target_02255854
#define NHTTPi_loadFromHdrRecvBuf target_02246354
#define NHTTPi_compareTokenN_HdrRecvBuf target_02246284
#define NHTTPi_RecvBufN target_0224647c
#define NHTTPi_SkipLineBuf target_0224740c
#define NHTTPi_SaveBuf target_02247358
#define gNhttpQuit target_02255860
#define NHTTPi_getReqFromReqQueue target_02245f3c
#define NHTTPi_idleCommThread target_02246034
#define NHTTPi_resolveHostname target_02246ca0
#define NHTTPi_SocOpen target_02247010
#define NHTTPi_SocConnect target_022470dc
#define NHTTPi_FreeSSL target_02247498
#define NHTTPi_SetSSLseed target_02246ff0
#define str_GET_ov030 target_02251ef8
#define str_POST_ov030 target_02251f00
#define str_HEAD_ov030 target_02251f08
#define gNhttpTextRoot target_02251f10
#define str_HTTP_1_1 target_02251f14
#define str_Host_ov030 target_02251f20
#define NHTTPi_getHdrFromList target_02245b94
#define gNhttpTextColon target_02251f2c
#define str_Content_Type_multipart_form_data_boundary target_02251f30
#define str_Content_Type_application_x_www_form_urlencoded target_02251f60
#define str_Content_Length_02251f94 target_02251f94
#define NHTTPi_intToStr target_02248b4c
#define str_Content_Disposition_form_data_name target_0224f028
#define gNhttpTextQuoteEnd target_02251fa8
#define str_Content_Type_application_octet_stream_Content_Tr target_0224f050
#define gNhttpTextBoundaryEnd target_02251fac
#define gNhttpTextEquals target_02251fb4
#define gNhttpTextAnd target_02251fb8
#define NHTTPi_SocSend target_022471a4
#define NHTTPi_strnicmp target_02247218
#define str_HTTP target_02251fbc
#define NHTTPi_findNextLineHdrRecvBuf target_02246144
#define str_Content_Length_02251fc4 target_02251fc4
#define str_Connection_02251fd4 target_02251fd4
#define str_Keep_Alive_ov030 target_02251fe0
#define str_Transfer_Encoding target_02251fec
#define str_chunked target_02252000
#define NHTTPi_strToHex target_022489cc
#define NHTTPi_RecvBuf target_02246454
#define gNhttpError target_02255850
#define NHTTPi_destroyRequestObject target_02246acc
#define NHTTPi_FlushClosedSockets target_02247574
/* NAMES END */
#include "wwdiy/dwc_move.h"

struct PollEntry {
    s32 socket;
    s16 events;
    s16 result;
};
extern "C" int SOC_Poll(PollEntry *entries, int count, int timeout, int timeoutHigh);

/* Send a block; a negative result ends the request, zero (the server closed
 * the connection) connects again and starts over. */
#define SEND(data, n)                                                              \
    do {                                                                           \
        int result_ = NHTTPi_SaveBuf(request, socket, &used, (void *)(data), n);   \
        if (result_ < 0)                                                           \
            goto done;                                                             \
        if (result_ == 0)                                                          \
            goto retry;                                                            \
    } while (0)

#define IS_LAST(field) ((field) == request->posts->prev)

/* The HTTP client's thread: takes one request after the other, sends it,
 * receives the answer into its response and calls its callback. The connection
 * is kept for the next request when the server allows that and the host is the
 * same. `used` counts what is in gNhttpBuffer, later the header's length. */
extern "C" void NHTTPi_CommThreadProc(void *arg)
{
    HttpSsl *oldSsl = 0;
    gNhttpClosedRing[CLOSED_HEAD] = 0;
    gNhttpClosedRing[CLOSED_TAIL] = 0;
    int socket = -1;
    int multipart = 0;
    int lastAddress = -1;
    int lastPort = -1;
    int connected = 0;
    int lastHttps = 0;
    HttpRequest *request;
    HttpResponse *response;
    int error;
    int used;
    int value;
    int colon;
    s8 last[12];                   /* a number's digits, or the last characters received */
    int address;

    while (gNhttpQuit == 0) {
        int id;
        NHTTPi_lockReqList();
        {
            HttpQueued *queued = NHTTPi_getReqFromReqQueue();
            if (queued == 0) {
                id = -1;
            } else {
                id = queued->id;
                request = queued->request;
                gNhttpCurrent = queued;
            }
        }
        NHTTPi_unlockReqList();
        if (id < 0) {
            NHTTPi_idleCommThread();
            continue;
        }
        response = request->response;
        if (request->canceled != 0)
            goto done;
        address = NHTTPi_resolveHostname(request);
        {
            if (address == 0) {
                error = NHTTP_ERROR_ADDRESS;
                goto done;
            }
            int same = 0;
            if (address == lastAddress && request->port == lastPort && request->https == lastHttps)
                same = 1;
            lastPort = request->port;
            lastHttps = request->https;
            lastAddress = address;
            connected &= same;
        }
        /* Connect, unless the last connection still works. */
        retry:
        {
            error = NHTTP_ERROR_NONE;
            if (socket >= 0) {
                PollEntry poll;
                poll.events = 9;
                poll.socket = socket;
                if (SOC_Poll(&poll, 1, 0xcc8d, 0) <= 0)
                    connected = 0;
                else if (poll.result & 0xe0)
                    connected = 0;
            }
            if (connected == 0) {
                if (socket >= 0) {
                    if (NHTTPi_SocClose(request, socket) < 0)
                        error = NHTTP_ERROR_NETWORK;
                    NHTTPi_PushClosedSocket(socket, &oldSsl);
                    socket = -1;
                    if (error != NHTTP_ERROR_NONE)
                        goto done;
                }
                socket = NHTTPi_SocOpen(request);
                if (socket < 0) {
                    error = NHTTP_ERROR_CONNECTION;
                    goto done;
                }
                if (request->https != 0) {
                    oldSsl = request->ssl;
                    request->ssl = 0;
                }
                NHTTPi_lockReqList();
                gNhttpCurrent->socket = socket;
                NHTTPi_unlockReqList();
                if (request->canceled != 0)
                    goto done;
                connected = NHTTPi_SocConnect(request, socket, address, request->port) >= 0;
            } else {
                if (request->https != 0) {
                    NHTTPi_FreeSSL(request->ssl);
                    request->ssl = 0;
                }
                NHTTPi_SetSSLseed();
                NHTTPi_lockReqList();
                gNhttpCurrent->socket = socket;
                NHTTPi_unlockReqList();
            }
        }
        if (request->canceled != 0)
            goto done;
        if (connected == 0) {
            error = NHTTP_ERROR_CONNECT;
            goto done;
        }
        /* The request line, the host and the caller's header fields. */
        used = 0;
        connected = 0;
        {
            int length = NHTTPi_strlen(request->url);
            error = NHTTP_ERROR_NETWORK;
            switch (request->method) {
            case NHTTP_GET:
                SEND(str_GET_ov030, 4);
                break;
            case NHTTP_POST:
                SEND(str_POST_ov030, 5);
                break;
            case NHTTP_HEAD:
                SEND(str_HEAD_ov030, 5);
                break;
            }
            int path = request->pathStart;
            if (length > path) {
                int n = length - path;
                if (n != 0)
                    SEND(request->url + path, n);
            } else {
                SEND(gNhttpTextRoot, 1);
            }
        }
        SEND(str_HTTP_1_1, 11);
        value = request->https ? 8 : 7;
        SEND(str_Host_ov030, 6);
        {
            int skip = value;
            int n = request->hostEnd - skip;
            if (n != 0)
                SEND(request->url + skip, n);
        }
        SEND(gNhttpTextLineEnd, 2);
        {
            HttpField *field;
            while ((field = (HttpField *)NHTTPi_getHdrFromList(&request->headers)) != 0) {
                int n = NHTTPi_strlen(field->label);
                if (n != 0)
                    SEND(field->label, n);
                SEND(gNhttpTextColon, 2);
                n = NHTTPi_strlen(field->value);
                if (n != 0)
                    SEND(field->value, n);
                SEND(gNhttpTextLineEnd, 2);
                gNhttpFree(field);
            }
        }
        /* A post's type and length: multipart when a value is binary. */
        if (request->method == NHTTP_POST) {
            HttpField *first = request->posts;
            int total = 0;
            multipart = 0;
            for (HttpField *field = first; field != 0;) {
                if (field->isBinary != 0) {
                    multipart = 1;
                    break;
                }
                if (field == first->prev)
                    break;
                field = field->next;
            }
            if (multipart) {
                for (HttpField *field = first; field != 0;) {
                    total += 0x16;
                    total += NHTTPi_strlen(field->label) + 0x29;
                    if (field->isBinary != 0)
                        total += 0x4b;
                    total = total + 2 + field->length + 2;
                    if (IS_LAST(field))
                        break;
                    field = field->next;
                }
                total += 0x18;
                SEND(str_Content_Type_multipart_form_data_boundary, 0x2c);
                SEND(request->boundary + 2, 0x12);
                SEND(gNhttpTextLineEnd, 2);
            } else {
                for (HttpField *field = first; field != 0;) {
                    total += NHTTPi_getUrlEncodedSize(field->label) + 1;
                    total += NHTTPi_getUrlEncodedSize(field->value);
                    if (IS_LAST(field))
                        break;
                    field = field->next;
                    total += 1;
                }
                SEND(str_Content_Type_application_x_www_form_urlencoded, 0x31);
            }
            SEND(str_Content_Length_02251f94, 0x10);
            value = NHTTPi_intToStr(last, total);
            if (value != 0)
                SEND(last, value);
            SEND(gNhttpTextLineEnd, 2);
        }
        SEND(gNhttpTextLineEnd, 2);
        /* The post's values. */
        if (request->method == NHTTP_POST) {
            if (multipart) {
                for (HttpField *field = request->posts; field != 0;) {
                    SEND(request->boundary, HTTP_BOUNDARY_LENGTH);
                    SEND(gNhttpTextLineEnd, 2);
                    SEND(str_Content_Disposition_form_data_name, 0x26);
                    {
                        int n = NHTTPi_strlen(field->label);
                        if (n != 0)
                            SEND(field->label, n);
                    }
                    SEND(gNhttpTextQuoteEnd, 3);
                    if (field->isBinary != 0)
                        SEND(str_Content_Type_application_octet_stream_Content_Tr, 0x4b);
                    SEND(gNhttpTextLineEnd, 2);
                    if (field->length != 0)
                        SEND(field->value, field->length);
                    SEND(gNhttpTextLineEnd, 2);
                    if (IS_LAST(field))
                        break;
                    field = field->next;
                }
                SEND(request->boundary, HTTP_BOUNDARY_LENGTH);
                SEND(gNhttpTextBoundaryEnd, 4);
            } else {
                for (HttpField *field = request->posts; field != 0;) {
                    for (int i = 0; ((s8 *)field->label)[i] != 0; i++) {
                        value = NHTTPi_encodeUrlChar(last, ((s8 *)field->label)[i]);
                        if (value != 0)
                            SEND(last, value);
                    }
                    SEND(gNhttpTextEquals, 1);
                    for (int i = 0; ((s8 *)field->value)[i] != 0; i++) {
                        value = NHTTPi_encodeUrlChar(last, ((s8 *)field->value)[i]);
                        if (value != 0)
                            SEND(last, value);
                    }
                    if (IS_LAST(field))
                        break;
                    SEND(gNhttpTextAnd, 1);
                    field = field->next;
                }
            }
        }
        if (used > 0) {
            int sent = NHTTPi_SocSend(request, socket, gNhttpBuffer, used, 0);
            if (sent < 0)
                goto done;
            if (sent == 0)
                goto retry;
        }

        /* Read the response header, a character at a time, up to the blank line. */
        {
            response->headerLength = 0;
            last[0] = 0;
            last[1] = 0;
            last[2] = 0;
            last[3] = 0;
            HttpHeaderBlock *block = response->extraHeader;
            error = NHTTP_ERROR_RESPONSE;
            used = 0;
            for (;;) {
                int received;
                if (request->canceled != 0)
                    goto done;
                if (used < HTTP_HEADER_FIRST) {
                    received = NHTTPi_SocRecv(request, socket, response->header + used, 1, 0);
                    last[used & 3] = *(s8 *)((u8 *)response + (0x20 + used)); /* response->header[used] */
                } else {
                    int index = used & (HTTP_HEADER_BLOCK - 1);
                    if (index == 0) {
                        if (block != 0) {
                            HttpHeaderBlock *next = (HttpHeaderBlock *)gNhttpAlloc(sizeof(HttpHeaderBlock), 4);
                            block->next = next;
                            block = next;
                        } else {
                            block = (HttpHeaderBlock *)gNhttpAlloc(sizeof(HttpHeaderBlock), 4);
                            response->extraHeader = block;
                        }
                        if (block == 0) {
                            error = NHTTP_ERROR_MEMORY;
                            goto done;
                        }
                        block->next = 0;
                    }
                    received = NHTTPi_SocRecv(request, socket, block->data + index, 1, 0);
                    last[used & 3] = *(s8 *)((u8 *)block + (4 + index)); /* block->data[index] */
                }
                if (received <= 0) {
                    error = NHTTP_ERROR_NETWORK;
                    goto done;
                }
                used += received;
                if (last[(used - 4) & 3] == '\r' && last[(used - 3) & 3] == '\n' &&
                    last[(used - 2) & 3] == '\r' && last[(used - 1) & 3] == '\n')
                    break;
            }
            response->headerLength = used;
        }
        /* "HTTP/x.y nnn", then the body's length and how it is sent. */
        if (response->headerLength == 0)
            goto done;
        if (!NHTTPi_loadFromHdrRecvBuf(response, gNhttpBuffer, 0, 14))
            goto done;
        if (NHTTPi_strnicmp(gNhttpBuffer, str_HTTP, 5) != 0 || gNhttpBuffer[8] != ' ')
            goto done;
        if (NHTTPi_strToInt(gNhttpBuffer + 9, 3) < 0)
            goto done;
        if (NHTTPi_findNextLineHdrRecvBuf(response, 12, response->headerLength, &colon) < 0)
            goto done;
        {
            int bodyLength = NHTTPi_getHeaderValue(response, str_Content_Length_02251fc4, &value);
            if (bodyLength == 0) {
                error = NHTTP_ERROR_NONE;
                goto done;
            }
            if (bodyLength > 0x400)
                goto done;
            if (bodyLength > 0) {
                if (!NHTTPi_loadFromHdrRecvBuf(response, gNhttpBuffer, value, bodyLength))
                    goto done;
                bodyLength = NHTTPi_strToInt(gNhttpBuffer, bodyLength);
                if (bodyLength < 0)
                    goto done;
                request->contentLength = bodyLength;
            } else {
                request->contentLength = -1;
            }
            connected = NHTTPi_getHeaderValue(response, str_Connection_02251fd4, &value);
            if (connected == 0)
                goto done;
            if (connected < 0) {
                /* Without "Connection:", HTTP 1.1 and later keep it. */
                s8 version[3];
                version[0] = gNhttpBuffer[5];
                version[1] = gNhttpBuffer[7];
                version[2] = 0;
                connected = NHTTPi_strToInt(version, 2) >= 11;
            } else if (connected > 0x400) {
                connected = 0;
            } else {
                connected =
                    NHTTPi_compareTokenN_HdrRecvBuf(response, value, value + connected, str_Keep_Alive_ov030, 0) == 0;
            }
            int chunked;
            {
                int length = NHTTPi_getHeaderValue(response, str_Transfer_Encoding, &value);
                if (length == 0)
                    goto done;
                if (length > 0x400)
                    chunked = 0;
                else if (length > 0)
                    chunked = NHTTPi_compareTokenN_HdrRecvBuf(response, value, value + length, str_chunked, ';') == 0;
                else
                    chunked = 0;
            }
            if (request->method == NHTTP_HEAD)
                goto done;
            /* A body of known length. */
            if (bodyLength >= 0) {
                while (bodyLength > 0 && !NHTTPi_isRecvBufFull(response, response->received)) {
                    int received = NHTTPi_RecvBufN(request, socket, response->received, bodyLength, 0);
                    if (received < 0)
                        goto done;
                    if (received == 0)
                        break;
                    bodyLength -= received;
                    response->received += received;
                }
                if (bodyLength != 0) {
                    error = NHTTPi_isRecvBufFull(response, response->received) ? NHTTP_ERROR_BUFFER_FULL
                                                                               : NHTTP_ERROR_NETWORK;
                    goto done;
                }
                error = NHTTP_ERROR_NONE;
                goto done;
            }
            error = NHTTP_ERROR_NETWORK;
            /* A body in pieces: before each, a line with its size in hexadecimal. */
            if (chunked) {
                int size;
                for (;;) {
                    last[0] = 0;
                    last[1] = 0;
                    used = 0;
                    do {
                        if (NHTTPi_SocRecv(request, socket, gNhttpBuffer + used, 1, 0) < 0)
                            goto done;
                        s8 character = gNhttpBuffer[used];
                        last[used & 1] = character;
                        if (character == ';' || (character == '\n' && last[(used - 1) & 1] == '\r')) {
                            if (character == '\n') {
                                value = used - 1;
                            } else {
                                value = used;
                                if (NHTTPi_SkipLineBuf(request, socket) <= 0)
                                    goto done;
                            }
                            if (value == 0)
                                goto done;
                            size = NHTTPi_strToHex(gNhttpBuffer, value);
                            if (size < 0)
                                goto done;
                            break;
                        }
                        used++;
                    } while (used < 0x400);
                    if (used == 0x400) {
                        error = NHTTP_ERROR_RESPONSE;
                        goto done;
                    }
                    if (size <= 0) {
                        NHTTPi_SkipLineBuf(request, socket);
                        error = NHTTP_ERROR_NONE;
                        goto done;
                    }
                    do {
                        int received = NHTTPi_RecvBufN(request, socket, response->received, size, 0);
                        if (received <= 0)
                            goto done;
                        size -= received;
                        response->received += received;
                        if (size == 0) {
                            /* the line end after the piece */
                            if (NHTTPi_SocRecv(request, socket, gNhttpBuffer, 1, 0) <= 0)
                                goto done;
                            if (NHTTPi_SocRecv(request, socket, gNhttpBuffer, 1, 0) <= 0)
                                goto done;
                        }
                    } while (size > 0);
                }
            }
            /* A body of unknown length: until the server closes the connection. */
            if (NHTTPi_isRecvBufFull(response, response->received))
                goto done;
            do {
                int received = NHTTPi_RecvBuf(request, socket, response->received, 0);
                if (received < 0)
                    goto done;
                if (received == 0) {
                    error = NHTTP_ERROR_NONE;
                    goto done;
                }
                response->received += received;
                if (NHTTPi_isRecvBufFull(response, response->received)) {
                    received = NHTTPi_SocRecv(request, socket, gNhttpBuffer, 1, 0);
                    if (received < 0)
                        goto done;
                    if (received != 0) {
                        error = NHTTP_ERROR_BUFFER_FULL;
                        goto done;
                    }
                }
            } while (!NHTTPi_isRecvBufFull(response, response->received));
        }

        /* The request is over: close the connection if need be and tell. */
    done:
        NHTTPi_lockReqList();
        gNhttpFree(gNhttpCurrent);
        gNhttpCurrent = 0;
        NHTTPi_unlockReqList();
        if (request->canceled != 0)
            error = NHTTP_ERROR_CANCELED;
        if (socket >= 0 && (connected == 0 || error != NHTTP_ERROR_NONE)) {
            if (NHTTPi_SocClose(request, socket) < 0)
                error = NHTTP_ERROR_NETWORK;
            NHTTPi_PushClosedSocket(socket, &oldSsl);
            socket = -1;
            connected = 0;
        }
        if (error == NHTTP_ERROR_NONE) {
            response->complete = 1;
        } else {
            response->complete = 0;
            gNhttpError = error;
        }
        {
            void *param = request->param;
            HttpCallback callback = request->callback;
            NHTTPi_destroyRequestObject(request);
            callback(error, response, param);
        }
    }
    if (socket >= 0) {
        NHTTPi_SocClose(request, socket);
        NHTTPi_PushClosedSocket(socket, &oldSsl);
    }
    NHTTPi_FlushClosedSockets();
}
