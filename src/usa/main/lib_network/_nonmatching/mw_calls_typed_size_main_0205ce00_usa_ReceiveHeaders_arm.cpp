/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReceiveHeaders main_0205ce00_usa_ReceiveHeaders
#define strncmp target_020ab684
#define Strlen_020ab40c target_020ab40c
#define gsimalloc target_020511fc
#define ghiAppendDataToBuffer target_02056f1c
#define ReceiveHeaders_data_020c47d8 target_020c47d8
#define gsifree target_0205122c
#define ghiDoReceive target_020576ac
#define ghiDecryptReceivedData target_0205756c
#define MemMove target_020a8c64
#define OS_SPrintf target_02092cbc
#define nonport_goastrdup target_020505e4
#define StrToLongBase10 target_020ad0a4
#define ghiProcessIncomingFileData target_0205cc78
#define ReceiveHeaders_data_020c47dc target_020c47dc
#define str_Location target_020c47e4
#define ReceiveHeaders_data_020c47f0 target_020c47f0
#define str_Content_Length_020c4800 target_020c4800
#define str_Transfer_Encoding_chunked target_020c4810
#define str_2147483647 target_020ba5fc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))

// GameSpy HTTP: read the response headers of a connection, then handle
// interim (1xx) and redirect (3xx) status codes and the Content-Length and
// chunked transfer-encoding headers.

extern "C" {
char *gsimalloc(int);
void gsifree(void *);
int ghiDoReceive(u8 *, char *, int *);
int ghiAppendDataToBuffer(u8 *, char *, int);
int ghiDecryptReceivedData(u8 *);
int strncmp(const char *, const char *, int);
// strstr. The comparator counts r2 as read (a conditional load), so the
// value retail leaves in r2 is passed as a third argument.
char *target_020ab7b4(const char *, const char *, int);
void MemMove(void *, const void *, int);
void target_02057304(u8 *);
void target_020574bc(u8 *, int, int);
int Strlen_020ab40c(const char *);
void OS_SPrintf(char *, const char *, int, int, char *);
char *nonport_goastrdup(const char *);
int StrToLongBase10(const char *);
int target_020501f4(int);
void ghiProcessIncomingFileData(u8 *, char *, int);
extern const char target_020c4760[];
extern const char ReceiveHeaders_data_020c47d8[];
extern const char ReceiveHeaders_data_020c47dc[];
extern const char str_Location[];
extern const char ReceiveHeaders_data_020c47f0[];
extern const char str_Content_Length_020c4800[];
extern const char str_Transfer_Encoding_chunked[];
extern const char str_2147483647[];
extern const u16 target_020bf8e8[];
}

// x / 100 by the reciprocal multiply; `low` receives the product's low word,
// which is what is left in r2 afterwards.
#define DIV100(x, low) (low = (int)((long long)(x) * (long long)0x51eb851f), ((int)(((long long)(x) * (long long)0x51eb851f) >> 32) >> 5) + ((unsigned)(x) >> 31))

#define IS_SPACE(c) ((unsigned)(c) < 0x80 ? (target_020bf8e8[c] & 0x100) : 0)

extern "C" void ReceiveHeaders(u8 *s) {
  int crlf = 1;
  int len;
  char *buf = gsimalloc(0x1000);
  if (!buf) {
    I32(s, 0x120) = 1;
    I32(s, 0x3c) = 1;
    return;
  }
  len = 0x1000;
  int state = ghiDoReceive(s, buf, &len);
  if (state == 3 || state == 1)
    goto done;
  if (state == 0) {
    if (I32(s, 0x194)) {
      if (!ghiAppendDataToBuffer(s + 0xc0, buf, len))
        goto done;
      if (!ghiDecryptReceivedData(s)) {
        I32(s, 0x120) = 1;
        I32(s, 0x3c) = 0x11;
        goto done;
      }
    } else {
      if (!ghiAppendDataToBuffer(s + 0x9c, buf, len))
        goto done;
    }
  }
  {
    char *data = (char *)I32(s, 0xa0);
    int index = I32(s, 0x11c);
    char *hdr = data + index;
    char *end;
    int r2 = 0x51eb851f;
    int low;
    if (DIV100(I32(s, 0x114), low) == 1 && (r2 = 2, 1) &&
        (strncmp(hdr, target_020c4760, 2) == 0 ||
         strncmp(hdr, ReceiveHeaders_data_020c47d8, 2) == 0)) {
      end = hdr;
      crlf = 0;
    } else {
      end = target_020ab7b4(hdr, ReceiveHeaders_data_020c47dc, r2);
    }
    if (!end)
      end = target_020ab7b4(hdr, ReceiveHeaders_data_020c47d8, r2);
    if (!end) {
      if (state == 2) {
        I32(s, 0x120) = 1;
        I32(s, 0x3c) = 7;
        I32(s, 0x50) = target_020501f4(I32(s, 0x4c));
      }
      goto done;
    }
    if (crlf == 1)
      end += 2;
    *end = 0;
    char *base = (char *)I32(s, 0xa0);
    char *body = end + 2;
    int old = I32(s, 0xa8);
    int headerLen = end - base + 1;
    I32(s, 0xa8) = headerLen;
    I32(s, 0xac) = headerLen;
    int code = DIV100(I32(s, 0x114), low);
    int rest = old - (body - base);
    if (code == 1) {
      if (rest) {
        MemMove((void *)I32(s, 0xa0), body, rest + 1);
        I32(s, 0xa8) = rest;
      } else {
        target_02057304(s + 0x9c);
      }
      if (I32(s, 0x17c)) {
        I32(s, 0x17c) = 0;
        I32(s, 0x10) = 6;
        target_020574bc(s, 0, 0);
      }
      I32(s, 0x10) = 8;
      target_020574bc(s, 0, 0);
      goto done;
    }
    if (code == 3) {
      if (I32(s, 0x130) > 10) {
        I32(s, 0x120) = 1;
        I32(s, 0x3c) = 0xb;
        goto done;
      }
      char *loc = target_020ab7b4(hdr, str_Location, low);
      if (loc) {
        char *p = loc + 9;
        while (IS_SPACE(*(signed char *)p))
          p++;
        char *q = p;
        while (*(signed char *)q != 0 && !IS_SPACE(*(signed char *)q))
          q++;
        *q = 0;
        if (*(signed char *)p == '/') {
          int n1 = Strlen_020ab40c((const char *)I32(s, 0x18));
          int n2 = Strlen_020ab40c(p);
          I32(s, 0x12c) = (int)gsimalloc(n1 + 0xe + n2);
          if (I32(s, 0x12c) == 0) {
            I32(s, 0x120) = 1;
            I32(s, 0x3c) = 1;
          }
          OS_SPrintf((char *)I32(s, 0x12c), ReceiveHeaders_data_020c47f0, I32(s, 0x18),
                          U16(s, 0x20), p);
        } else {
          I32(s, 0x12c) = (int)nonport_goastrdup(p);
          if (I32(s, 0x12c) == 0) {
            I32(s, 0x120) = 1;
            I32(s, 0x3c) = 1;
          }
        }
        goto done;
      }
    }
    char *length = target_020ab7b4(hdr, str_Content_Length_020c4800, low);
    if (length) {
      char limit[11];
      for (int i = 0; i < 11; i++)
        limit[i] = str_2147483647[i];
      char *num = length + 0x10;
      char *e = num;
      int n = Strlen_020ab40c(limit);
      while (e && *(signed char *)e != 0 && *(signed char *)e != '\n' &&
             *(signed char *)e != '\r' && *(signed char *)e != ' ')
        e++;
      int digits = e - num;
      if (digits > n) {
        I32(s, 0x120) = 1;
        I32(s, 0x3c) = 0x10;
        goto done;
      }
      if (n == digits && strncmp(num, limit, digits) >= 0) {
        I32(s, 0x120) = 1;
        I32(s, 0x3c) = 0x10;
        goto done;
      }
      I32(s, 0x128) = StrToLongBase10(num);
      low = digits;
    }
    int chunked = target_020ab7b4(hdr, str_Transfer_Encoding_chunked, low) != 0;
    I32(s, 0x134) = chunked;
    if (chunked) {
      s[0x138] = 0;
      I32(s, 0x144) = 0;
      I32(s, 0x148) = 0;
      I32(s, 0x14c) = 0;
    }
    if ((unsigned)(I32(s, 0xc) - 3) <= 1) {
      I32(s, 0x120) = 1;
      goto done;
    }
    I32(s, 0x10) = 10;
    if (length && I32(s, 0x128) == 0) {
      I32(s, 0x120) = 1;
      goto done;
    }
    if (rest > 0)
      ghiProcessIncomingFileData(s, body, rest);
  }
done:
  gsifree(buf);
}
