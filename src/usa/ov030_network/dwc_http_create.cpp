#include "wwdiy/dwc_core.h"

extern "C" char str_ALLOC_http_lowrecvbuf[], str_ALLOC_http_lowsendbuf[];
extern "C" void MI_CpuFill8(void *, int, unsigned);
extern "C" int DWCi_Http_AllocBuffer(HttpWork *, HttpBuffer *, int),
    DWCi_Http_SetHostinfo(HttpWork *, const char *), DWCi_Http_WriteBasicHeader(HttpWork *);

struct ParamWords {            /* copied as words */
  int words[7];
};

/* Prepares an HTTP request for a URL: its buffers, the host and the first
 * lines. Returns 0 or an error. */
extern "C" int DWC_Http_Create(HttpWork *http, HttpParam *param) {
  DwcAlloc alloc = param->alloc;
  MI_CpuFill8(http, 0, sizeof(HttpWork));
  http->contentLength = -1;
  http->received = -1;
  *(ParamWords *)&http->param = *(ParamWords *)param;
  if (!(http->lowRecvBuffer = (char *)alloc(str_ALLOC_http_lowrecvbuf, HTTP_LOW_RECV_SIZE))) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!(http->lowSendBuffer = (char *)alloc(str_ALLOC_http_lowsendbuf, HTTP_LOW_SEND_SIZE))) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!DWCi_Http_AllocBuffer(http, &http->response, http->param.responseSize)) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!DWCi_Http_SetHostinfo(http, param->url)) {
    http->error = HTTP_ERROR_MEMORY;
    return HTTP_ERROR_MEMORY;
  }
  if (!(http->error = DWCi_Http_WriteBasicHeader(http)))
    http->ready = 255;
  return http->error;
}
