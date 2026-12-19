/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StringToInt target_02248ab4
#define GetHeaderValue target_02246db0
#define NHTTPi_getUrlEncodedSize target_022488d4
#define NHTTPi_loadFromHdrRecvBuf target_02246354
#define CompareHeaderToken target_02246284
#define SaveBuffer target_02247358
#define ResolveHostname target_02246ca0
#define SOC_Poll target_0207ad60
#define NHTTPi_getHdrFromList target_02245b94
#define IntToString target_02248b4c
#define FindNextHeaderLine target_02246144
#define StringToHex target_022489cc
#define str_GET_ov030 target_02251ef8
#define str_POST_ov030 target_02251f00
#define str_HEAD_ov030 target_02251f08
#define str_Host_ov030 target_02251f20
#define str_Content_Type_multipart_form_data_boundary target_02251f30
#define str_Content_Type_application_x_www_form_urlencoded target_02251f60
#define str_Content_Length_02251f94 target_02251f94
#define str_Content_Disposition_form_data_name target_0224f028
#define str_Content_Type_application_octet_stream_Content_Tr target_0224f050
#define str_HTTP target_02251fbc
#define str_Content_Length_02251fc4 target_02251fc4
#define str_Connection_02251fd4 target_02251fd4
#define str_Keep_Alive_ov030 target_02251fe0
#define str_Transfer_Encoding target_02251fec
#define str_chunked target_02252000
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S8(p, o) (*(s8 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

/* Send a block; a negative result aborts, zero reconnects and retries. */
#define SEND(data, n)                                              \
  do {                                                             \
    int r_ = SaveBuffer(req, sock, &sent, (void *)(data), n); \
    if (r_ < 0)                                                    \
      goto done;                                                   \
    if (r_ == 0)                                                   \
      goto retry;                                                  \
  } while (0)

#define IS_LAST(p) ((p) == *(u8 **)PTR(req, 0x38))

struct PollFd {
  s32 fd;
  s16 events;
  s16 revents;
};

typedef void (*FreeFn)(void *);
typedef u8 *(*AllocFn)(int, int);
typedef void (*DoneFn)(int, void *, int);

extern "C" void target_02245f6c(void);
extern "C" u8 *target_02245f3c(void);
extern "C" void target_02245f80(void);
extern "C" void target_02246034(void);
extern "C" int ResolveHostname(u8 *);
extern "C" int SOC_Poll(PollFd *, int, int, int);
extern "C" int target_02247090(u8 *, int);
extern "C" void target_022474d4(int, int *);
extern "C" int target_02247010(u8 *);
extern "C" int target_022470dc(u8 *, int, int, int);
extern "C" void target_02247498(int);
extern "C" void target_02246ff0(void);
extern "C" int target_02247280(void *);
extern "C" int SaveBuffer(u8 *, int, int *, void *, int);
extern "C" u8 *NHTTPi_getHdrFromList(void *);
extern "C" int NHTTPi_getUrlEncodedSize(void *);
extern "C" int IntToString(s8 *, int);
extern "C" int target_0224893c(s8 *, int);
extern "C" int target_022471a4(u8 *, int, void *, int, int);
extern "C" int target_02247158(u8 *, int, void *, int, int);
extern "C" int NHTTPi_loadFromHdrRecvBuf(u8 *, void *, int, int);
extern "C" int target_02247218(void *, void *, int);
extern "C" int StringToInt(void *, int);
extern "C" int FindNextHeaderLine(u8 *, int, int, int *);
extern "C" int GetHeaderValue(u8 *, void *, int *);
extern "C" int CompareHeaderToken(u8 *, int, int, void *, int);
extern "C" int target_0224647c(u8 *, int, int, int, int);
extern "C" int target_02246440(u8 *, int);
extern "C" int target_0224740c(u8 *, int);
extern "C" int StringToHex(void *, int);
extern "C" int target_02246454(u8 *, int, int, int);
extern "C" void target_02246acc(u8 *);
extern "C" void target_02247574(void);

extern "C" s32 target_0225624c[];
extern "C" s32 target_02255860;
extern "C" u8 *target_0225585c;
extern "C" FreeFn target_02255858;
extern "C" AllocFn target_02255854;
extern "C" s32 target_02255850;
extern "C" s8 target_02256294[];
extern "C" u8 str_GET_ov030[];
extern "C" u8 str_POST_ov030[];
extern "C" u8 str_HEAD_ov030[];
extern "C" u8 target_02251f10[];
extern "C" u8 target_02251f14[];
extern "C" u8 str_Host_ov030[];
extern "C" u8 target_02251f28[];
extern "C" u8 target_02251f2c[];
extern "C" u8 str_Content_Type_multipart_form_data_boundary[];
extern "C" u8 str_Content_Type_application_x_www_form_urlencoded[];
extern "C" u8 str_Content_Length_02251f94[];
extern "C" u8 str_Content_Disposition_form_data_name[];
extern "C" u8 target_02251fa8[];
extern "C" u8 str_Content_Type_application_octet_stream_Content_Tr[];
extern "C" u8 target_02251fac[];
extern "C" u8 target_02251fb4[];
extern "C" u8 target_02251fb8[];
extern "C" u8 str_HTTP[];
extern "C" u8 str_Content_Length_02251fc4[];
extern "C" u8 str_Connection_02251fd4[];
extern "C" u8 str_Keep_Alive_ov030[];
extern "C" u8 str_Transfer_Encoding[];
extern "C" u8 str_chunked[];

extern "C" void ov030_022475d4_usa_Function(void) {
  int saved = 0;
  target_0225624c[0] = 0;
  target_0225624c[1] = 0;
  int sock = -1;
  int multipart = 0;
  int prevHost = -1;
  int prevPort = -1;
  int keep = 0;
  int prevSecure = 0;
  u8 *req;
  u8 *resp;
  int err;
  int sent;
  int value;
  int cookie;
  s8 buf[12];
  int host;

  while (target_02255860 == 0) {
    int id;
    target_02245f6c();
    {
      u8 *obj = target_02245f3c();
      if (obj == 0) {
        id = -1;
      } else {
        id = I32(obj, 8);
        req = PTR(obj, 0xc);
        target_0225585c = obj;
      }
    }
    target_02245f80();
    if (id < 0) {
      target_02246034();
      continue;
    }
    resp = PTR(req, 0x30);
    if (I32(req, 4) != 0)
      goto done;
    host = ResolveHostname(req);
    {
      if (host == 0) {
        err = 4;
        goto done;
      }
      int same = 0;
      if (host == prevHost && I32(req, 0x28) == prevPort && I32(req, 8) == prevSecure)
        same = 1;
      prevPort = I32(req, 0x28);
      prevSecure = I32(req, 8);
      prevHost = host;
      keep &= same;
    }
    retry:
    {
      err = 0;
      if (sock >= 0) {
        PollFd pfd;
        pfd.events = 9;
        pfd.fd = sock;
        if (SOC_Poll(&pfd, 1, 0xcc8d, 0) <= 0)
          keep = 0;
        else if (pfd.revents & 0xe0)
          keep = 0;
      }
      if (keep == 0) {
        if (sock >= 0) {
          if (target_02247090(req, sock) < 0)
            err = 10;
          target_022474d4(sock, &saved);
          sock = -1;
          if (err != 0)
            goto done;
        }
        sock = target_02247010(req);
        if (sock < 0) {
          err = 3;
          goto done;
        }
        if (I32(req, 8) != 0) {
          saved = I32(req, 0x20);
          I32(req, 0x20) = 0;
        }
        target_02245f6c();
        I32(target_0225585c, 0x10) = sock;
        target_02245f80();
        if (I32(req, 4) != 0)
          goto done;
        keep = target_022470dc(req, sock, host, I32(req, 0x28)) >= 0;
      } else {
        if (I32(req, 8) != 0) {
          target_02247498(I32(req, 0x20));
          I32(req, 0x20) = 0;
        }
        target_02246ff0();
        target_02245f6c();
        I32(target_0225585c, 0x10) = sock;
        target_02245f80();
      }
    }
    if (I32(req, 4) != 0)
      goto done;
    if (keep == 0) {
      err = 5;
      goto done;
    }
    sent = 0;
    keep = 0;
    {
      int len = target_02247280(PTR(req, 0x24));
      err = 10;
      switch (I32(req, 0x40)) {
      case 0:
        SEND(str_GET_ov030, 4);
        break;
      case 1:
        SEND(str_POST_ov030, 5);
        break;
      case 2:
        SEND(str_HEAD_ov030, 5);
        break;
      }
      int off = I32(req, 0x10);
      if (len > off) {
        int n = len - off;
        if (n != 0)
          SEND(PTR(req, 0x24) + off, n);
      } else {
        SEND(target_02251f10, 1);
      }
    }
    SEND(target_02251f14, 11);
    value = I32(req, 8) ? 8 : 7;
    SEND(str_Host_ov030, 6);
    {
      int skip = value;
      int n = I32(req, 0xc) - skip;
      if (n != 0)
        SEND(PTR(req, 0x24) + skip, n);
    }
    SEND(target_02251f28, 2);
    {
      u8 *h;
      while ((h = NHTTPi_getHdrFromList(req + 0x34)) != 0) {
        int n = target_02247280(PTR(h, 8));
        if (n != 0)
          SEND(PTR(h, 8), n);
        SEND(target_02251f2c, 2);
        n = target_02247280(PTR(h, 0xc));
        if (n != 0)
          SEND(PTR(h, 0xc), n);
        SEND(target_02251f28, 2);
        target_02255858(h);
      }
    }
    if (I32(req, 0x40) == 1) {
      u8 *head = PTR(req, 0x38);
      int total = 0;
      multipart = 0;
      for (u8 *p = head; p != 0;) {
        if (I32(p, 0x14) != 0) {
          multipart = 1;
          break;
        }
        if (p == *(u8 **)head)
          break;
        p = PTR(p, 4);
      }
      if (multipart) {
        for (u8 *p = head; p != 0;) {
          total += 0x16;
          total += target_02247280(PTR(p, 8)) + 0x29;
          if (I32(p, 0x14) != 0)
            total += 0x4b;
          total = total + 2 + I32(p, 0x10) + 2;
          if (IS_LAST(p))
            break;
          p = PTR(p, 4);
        }
        total += 0x18;
        SEND(str_Content_Type_multipart_form_data_boundary, 0x2c);
        SEND(req + 0x46, 0x12);
        SEND(target_02251f28, 2);
      } else {
        for (u8 *p = head; p != 0;) {
          total += NHTTPi_getUrlEncodedSize(PTR(p, 8)) + 1;
          total += NHTTPi_getUrlEncodedSize(PTR(p, 0xc));
          if (IS_LAST(p))
            break;
          p = PTR(p, 4);
          total += 1;
        }
        SEND(str_Content_Type_application_x_www_form_urlencoded, 0x31);
      }
      SEND(str_Content_Length_02251f94, 0x10);
      value = IntToString(buf, total);
      if (value != 0)
        SEND(buf, value);
      SEND(target_02251f28, 2);
    }
    SEND(target_02251f28, 2);
    if (I32(req, 0x40) == 1) {
      if (multipart) {
        for (u8 *p = PTR(req, 0x38); p != 0;) {
          SEND(req + 0x44, 0x14);
          SEND(target_02251f28, 2);
          SEND(str_Content_Disposition_form_data_name, 0x26);
          {
            int n = target_02247280(PTR(p, 8));
            if (n != 0)
              SEND(PTR(p, 8), n);
          }
          SEND(target_02251fa8, 3);
          if (I32(p, 0x14) != 0)
            SEND(str_Content_Type_application_octet_stream_Content_Tr, 0x4b);
          SEND(target_02251f28, 2);
          if (I32(p, 0x10) != 0)
            SEND(PTR(p, 0xc), I32(p, 0x10));
          SEND(target_02251f28, 2);
          if (IS_LAST(p))
            break;
          p = PTR(p, 4);
        }
        SEND(req + 0x44, 0x14);
        SEND(target_02251fac, 4);
      } else {
        for (u8 *p = PTR(req, 0x38); p != 0;) {
          for (int i = 0; S8(PTR(p, 8), i) != 0; i++) {
            value = target_0224893c(buf, S8(PTR(p, 8), i));
            if (value != 0)
              SEND(buf, value);
          }
          SEND(target_02251fb4, 1);
          for (int i = 0; S8(PTR(p, 0xc), i) != 0; i++) {
            value = target_0224893c(buf, S8(PTR(p, 0xc), i));
            if (value != 0)
              SEND(buf, value);
          }
          if (IS_LAST(p))
            break;
          SEND(target_02251fb8, 1);
          p = PTR(p, 4);
        }
      }
    }
    if (sent > 0) {
      int r = target_022471a4(req, sock, target_02256294, sent, 0);
      if (r < 0)
        goto done;
      if (r == 0)
        goto retry;
    }

    /* Read the response header up to the blank line. */
    {
      I32(resp, 0) = 0;
      buf[0] = 0;
      buf[1] = 0;
      buf[2] = 0;
      buf[3] = 0;
      u8 *blk = PTR(resp, 0x1c);
      err = 7;
      sent = 0;
      for (;;) {
        int r;
        if (I32(req, 4) != 0)
          goto done;
        if (sent < 0x400) {
          r = target_02247158(req, sock, resp + 0x20 + sent, 1, 0);
          buf[sent & 3] = S8(resp, 0x20 + sent);
        } else {
          int k = sent & 0x1ff;
          if (k == 0) {
            if (blk != 0) {
              u8 *nb = target_02255854(0x204, 4);
              *(u8 **)blk = nb;
              blk = nb;
            } else {
              blk = target_02255854(0x204, 4);
              PTR(resp, 0x1c) = blk;
            }
            if (blk == 0) {
              err = 1;
              goto done;
            }
            *(u8 **)blk = 0;
          }
          r = target_02247158(req, sock, blk + 4 + k, 1, 0);
          buf[sent & 3] = S8(blk, 4 + k);
        }
        if (r <= 0) {
          err = 10;
          goto done;
        }
        sent += r;
        if (buf[(sent - 4) & 3] == 0xd && buf[(sent - 3) & 3] == 0xa &&
            buf[(sent - 2) & 3] == 0xd && buf[(sent - 1) & 3] == 0xa)
          break;
      }
      I32(resp, 0) = sent;
    }
    if (I32(resp, 0) == 0)
      goto done;
    if (!NHTTPi_loadFromHdrRecvBuf(resp, target_02256294, 0, 0xe))
      goto done;
    if (target_02247218(target_02256294, str_HTTP, 5) != 0 || target_02256294[8] != 0x20)
      goto done;
    if (StringToInt(target_02256294 + 9, 3) < 0)
      goto done;
    if (FindNextHeaderLine(resp, 0xc, I32(resp, 0), &cookie) < 0)
      goto done;
    {
      int clen = GetHeaderValue(resp, str_Content_Length_02251fc4, &value);
      if (clen == 0) {
        err = 0;
        goto done;
      }
      if (clen > 0x400)
        goto done;
      if (clen > 0) {
        if (!NHTTPi_loadFromHdrRecvBuf(resp, target_02256294, value, clen))
          goto done;
        clen = StringToInt(target_02256294, clen);
        if (clen < 0)
          goto done;
        I32(req, 0x14) = clen;
      } else {
        I32(req, 0x14) = -1;
      }
      keep = GetHeaderValue(resp, str_Connection_02251fd4, &value);
      if (keep == 0)
        goto done;
      if (keep < 0) {
        s8 ver[3];
        ver[0] = target_02256294[5];
        ver[1] = target_02256294[7];
        ver[2] = 0;
        keep = StringToInt(ver, 2) >= 0xb;
      } else if (keep > 0x400) {
        keep = 0;
      } else {
        keep = CompareHeaderToken(resp, value, value + keep, str_Keep_Alive_ov030, 0) == 0;
      }
      int chunked;
      {
        int n = GetHeaderValue(resp, str_Transfer_Encoding, &value);
        if (n == 0)
          goto done;
        if (n > 0x400)
          chunked = 0;
        else if (n > 0)
          chunked = CompareHeaderToken(resp, value, value + n, str_chunked, 0x3b) == 0;
        else
          chunked = 0;
      }
      if (I32(req, 0x40) == 2)
        goto done;
      if (clen >= 0) {
        while (clen > 0 && !target_02246440(resp, I32(resp, 4))) {
          int r = target_0224647c(req, sock, I32(resp, 4), clen, 0);
          if (r < 0)
            goto done;
          if (r == 0)
            break;
          clen -= r;
          I32(resp, 4) += r;
        }
        if (clen != 0) {
          err = target_02246440(resp, I32(resp, 4)) ? 6 : 10;
          goto done;
        }
        err = 0;
        goto done;
      }
      err = 10;
      if (chunked) {
        int size;
        for (;;) {
          buf[0] = 0;
          buf[1] = 0;
          sent = 0;
          do {
            if (target_02247158(req, sock, target_02256294 + sent, 1, 0) < 0)
              goto done;
            s8 c = target_02256294[sent];
            buf[sent & 1] = c;
            if (c == 0x3b || (c == 0xa && buf[(sent - 1) & 1] == 0xd)) {
              if (c == 0xa) {
                value = sent - 1;
              } else {
                value = sent;
                if (target_0224740c(req, sock) <= 0)
                  goto done;
              }
              if (value == 0)
                goto done;
              size = StringToHex(target_02256294, value);
              if (size < 0)
                goto done;
              break;
            }
            sent++;
          } while (sent < 0x400);
          if (sent == 0x400) {
            err = 7;
            goto done;
          }
          if (size <= 0) {
            target_0224740c(req, sock);
            err = 0;
            goto done;
          }
          do {
            int r = target_0224647c(req, sock, I32(resp, 4), size, 0);
            if (r <= 0)
              goto done;
            size -= r;
            I32(resp, 4) += r;
            if (size == 0) {
              if (target_02247158(req, sock, target_02256294, 1, 0) <= 0)
                goto done;
              if (target_02247158(req, sock, target_02256294, 1, 0) <= 0)
                goto done;
            }
          } while (size > 0);
        }
      }
      if (target_02246440(resp, I32(resp, 4)))
        goto done;
      do {
        int r = target_02246454(req, sock, I32(resp, 4), 0);
        if (r < 0)
          goto done;
        if (r == 0) {
          err = 0;
          goto done;
        }
        I32(resp, 4) += r;
        if (target_02246440(resp, I32(resp, 4))) {
          r = target_02247158(req, sock, target_02256294, 1, 0);
          if (r < 0)
            goto done;
          if (r != 0) {
            err = 6;
            goto done;
          }
        }
      } while (!target_02246440(resp, I32(resp, 4)));
    }

  done:
    target_02245f6c();
    target_02255858(target_0225585c);
    target_0225585c = 0;
    target_02245f80();
    if (I32(req, 4) != 0)
      err = 8;
    if (sock >= 0 && (keep == 0 || err != 0)) {
      if (target_02247090(req, sock) < 0)
        err = 10;
      target_022474d4(sock, &saved);
      sock = -1;
      keep = 0;
    }
    if (err == 0) {
      I32(resp, 8) = 1;
    } else {
      I32(resp, 8) = 0;
      target_02255850 = err;
    }
    {
      int arg = I32(req, 0x2c);
      DoneFn fn = (DoneFn)PTR(req, 0x3c);
      target_02246acc(req);
      fn(err, resp, arg);
    }
  }
  if (sock >= 0) {
    target_02247090(req, sock);
    target_022474d4(sock, &saved);
  }
  target_02247574();
}
