/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ParseHttpResponse ov030_0221214c_usa_ParseHttpResponse
#define Strlen_020ab40c target_020ab40c
#define MemFill32_0209561c target_0209561c
#define strncmp target_020ab684
/* NAMES END */
typedef unsigned char u8;

#define PTR(p, o) (*(char **)((u8 *)(p) + (o)))

struct FieldBuffer {
    char *data;
    int capacity;
    int length;
};

extern "C" {
void MemFill32_0209561c(void *, int, unsigned);
char *target_020ab7b4(const char *, const char *);
unsigned Strlen_020ab40c(const char *);
int strncmp(const char *, const char *, unsigned);
int target_02211ff8(u8 *, FieldBuffer *, const char *, const char *);
extern char target_0224f4fc[];
extern char target_0224f6bc[];
extern char target_0224f6c0[];
extern char target_0224f6cc[];
extern char target_0224f52c[];
extern char target_0224f6d0[];
extern char target_0224f6d4[];
extern char target_0224f6d8[];
}

extern "C" int ParseHttpResponse(u8 *self, int mode) {
    FieldBuffer buf;
    buf.data = (char *)(self + 0x1a38);
    buf.capacity = 0x20;
    buf.length = 0;
    MemFill32_0209561c(self + 0x1a38, 0, 0x100);
    char *text = PTR(self, 0x1a08);
    char *bodyMark = target_020ab7b4(text, target_0224f4fc);
    if (bodyMark == 0)
        return 0;
    char *end = bodyMark + 4 + Strlen_020ab40c(bodyMark + 4);
    char *status = target_020ab7b4(text, target_0224f6bc);
    if (status == 0)
        return 0;
    char saved = status[4];
    status[4] = 0;
    int r = target_02211ff8(self, &buf, target_0224f6c0, status + 1);
    status[4] = saved;
    if (r != 1)
        return 0;
    if (mode == 1 || strncmp(status + 1, target_0224f6cc, 3) != 0)
        return 1;

    char *eol = target_020ab7b4(status + 5, target_0224f52c);
    if (eol == 0)
        return 0;
    char *line = eol + 2;
    while (line[0] != 0xd && line[1] != 0xa) {
        char *colon = target_020ab7b4(line, target_0224f6d0);
        if (colon == 0)
            break;
        char c1 = *colon;
        *colon = 0;
        char *value = colon + 2;
        char *lineEnd = target_020ab7b4(value, target_0224f52c);
        if (lineEnd == 0) {
            *colon = c1;
            break;
        }
        char c2 = *lineEnd;
        *lineEnd = 0;
        if (target_02211ff8(self, &buf, line, value) != 1) {
            *colon = c1;
            *lineEnd = c2;
            return 0;
        }
        unsigned n = Strlen_020ab40c(value);
        *colon = c1;
        *lineEnd = c2;
        line = value + n + 2;
    }

    char *p = bodyMark + 4;
    while (p < end) {
        char *eq = target_020ab7b4(p, target_0224f6d4);
        if (eq == 0)
            break;
        char c1 = *eq;
        *eq = 0;
        char *value = eq + 1;
        char *sep = target_020ab7b4(value, target_0224f6d8);
        if (sep == 0)
            sep = target_020ab7b4(value, target_0224f52c);
        char c2;
        if (sep != 0) {
            c2 = *sep;
            *sep = 0;
        }
        if (target_02211ff8(self, &buf, p, value) != 1) {
            *eq = c1;
            if (sep != 0)
                *sep = c2;
            return 0;
        }
        unsigned n = Strlen_020ab40c(value);
        *eq = c1;
        if (sep != 0)
            *sep = c2;
        p = value + n + 1;
    }
    return 1;
}
