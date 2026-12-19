/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HttpCreateRequest ov030_022464ec_usa_HttpCreateRequest
#define StringToHex target_022489cc
#define HttpCreateRequest_data_02251ed4 target_02251ed4
#define str_https_02251edc target_02251edc
#define str_t9Sf4yfjf1RtvDu3AA target_0224f010
#define NHTTPi_strtonum target_02248c8c
/* NAMES END */
typedef unsigned char u8;
typedef void *(*Alloc)(int, int);
typedef void (*Free)(void *);
struct Ssl {
  u8 pad[0x800];
  char *host;
};
struct Request {
  int pad[2], https, hostEnd, pathStart, pad2[3];
  Ssl *ssl;
  char *url;
  int port;
  void *user;
  u8 *response;
  int pad3[2];
  void *callback;
  int method;
  u8 options[20];
};
extern "C" {
extern int target_02255850;
extern Alloc target_02255854;
extern Free target_02255858;
extern char HttpCreateRequest_data_02251ed4[], str_https_02251edc[], str_t9Sf4yfjf1RtvDu3AA[];
void target_0224728c(void *, int);
int target_02247280(char *), target_02247218(char *, char *, int),
    StringToHex(char *, int), NHTTPi_strtonum(char *, int);
void target_022472a0(void *, const void *, int);
}
extern "C" Request *HttpCreateRequest(char *url, int method,
                                                         void *buffer, int size,
                                                         void *callback,
                                                         void *user) {
  int path;
  int i;
  int prefix;
  int count;
  int len;
  int out;
  char *host;
  Request *req;
  int escape;
  req = 0;
  if (method != 0 && method != 1 && method != 2) {
    target_02255850 = 11;
    goto fail;
  }
  if (!size) {
    target_02255850 = 11;
    goto fail;
  }
  req = (Request *)target_02255854(0x58, 4);
  if (!req) {
    target_02255850 = 1;
    goto fail;
  }
  target_0224728c(req, 0x58);
  req->response = (u8 *)target_02255854(0x420, 4);
  if (!req->response) {
    target_02255850 = 1;
    goto fail;
  }
  target_0224728c(req->response, 0x420);
  *(void **)(req->response + 0x18) = buffer;
  *(int *)(req->response + 12) = size;
  {
    len = target_02247280(url);
    if (len <= 7) {
      target_02255850 = 4;
      goto fail;
    }
    prefix = 7;
    req->port = 80;
    if (target_02247218(url, HttpCreateRequest_data_02251ed4, 7)) {
      if (target_02247218(url, str_https_02251edc, 8)) {
        target_02255850 = 4;
        goto fail;
      }
      req->https = 1;
      req->port = 443;
      prefix = 8;
    }
    len -= prefix;
    host = url + prefix;
    if (len <= 0) {
      target_02255850 = 4;
      goto fail;
    }
    i = 0;
    count = 0;
    escape = 0;
    for (; i < len && host[i] != '/'; i++) {
      if (escape == 2)
        escape--;
      else if (escape == 1) {
        signed char ch = StringToHex(host + (i - 1), 2);
        --escape;
        if (ch < 0) {
          target_02255850 = 4;
          goto fail;
        }
        if (ch == '/') {
          --count;
          break;
        }
      } else if (host[i] == '%') {
        escape = 2;
        count++;
      }
    }
    if (escape) {
      target_02255850 = 4;
      goto fail;
    }
    req->url = (char *)target_02255854(prefix + len - count * 2 + 1, 4);
    if (!req->url) {
      target_02255850 = 1;
      goto fail;
    }
    target_022472a0(req->url, url, prefix);
    i = 0;
    out = 0;
    escape = 0;
    path = 0;
    for (; i < len; i++) {
      if (escape == 2)
        --escape;
      else if (escape == 1) {
        signed char c = StringToHex(host + (i - 1), 2);
        (req->url + prefix)[out - 1] = c;
        --escape;
        if (c == '/')
          path = 1;
      } else {
        char c = host[i];
        if (c == '/')
          path = 1;
        if (!path && c == '%')
          escape = 2;
        else
          (req->url + prefix)[out] = c;
        out++;
      }
    }
    req->url[prefix + out] = 0;
    char *text = req->url + prefix;
    for (i = 0; i < out; i++) {
      if (text[i] == '/' || text[i] == ':') {
        req->hostEnd = i + prefix;
        break;
      }
    }
    if (i == out) {
      req->pathStart = req->hostEnd = i + prefix;
    } else if (text[i] == '/')
      req->pathStart = req->hostEnd;
    else if (text[i] == ':') {
      for (; i < out; i++)
        if (text[i] == '/') {
          req->pathStart = i + prefix;
          break;
        }
      if (i == out)
        req->pathStart = i + prefix;
      else {
        int start = req->hostEnd + 1;
        int port = NHTTPi_strtonum(req->url + start, req->pathStart - start);
        if (port < 0)
          port = req->port;
        else if (port > 65535) {
          target_02255850 = 4;
          goto fail;
        }
        req->port = (unsigned short)port;
      }
    }
    if (req->https) {
      int size = req->hostEnd - prefix;
      req->ssl = (Ssl *)target_02255854(0x830, 4);
      if (!req->ssl) {
        target_02255850 = 1;
        goto fail;
      }
      target_0224728c(req->ssl, 0x830);
      req->ssl->host = (char *)target_02255854(size + 1, 4);
      if (!req->ssl->host) {
        target_02255850 = 1;
        goto fail;
      }
      target_022472a0(req->ssl->host, req->url + prefix, size);
      req->ssl->host[size] = 0;
    }
    target_022472a0(req->options, str_t9Sf4yfjf1RtvDu3AA, 20);
    req->user = user;
    req->method = method;
    req->callback = callback;
    return req;
  }
fail:
  if (req) {
    if (req->ssl) {
      if (req->ssl->host)
        target_02255858(req->ssl->host);
      target_02255858(req->ssl);
    }
    if (req->url)
      target_02255858(req->url);
    if (req->response)
      target_02255858(req->response);
    target_02255858(req);
  }
  return 0;
}
