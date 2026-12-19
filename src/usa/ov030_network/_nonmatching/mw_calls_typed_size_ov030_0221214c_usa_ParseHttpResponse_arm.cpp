/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_ParseResult ov030_0221214c_usa_ParseHttpResponse
#define strstr target_020ab7b4
#define Strlen_020ab40c target_020ab40c
#define DWCi_Http_AddResult target_02211ff8
#define MI_CpuFill8 target_0209561c
#define strncmp target_020ab684
#define DWC_Http_ParseResult_data_0224f6bc target_0224f6bc
#define str_httpresult_0224f6c0 target_0224f6c0
#define DWC_Http_ParseResult_data_0224f6cc target_0224f6cc
#define DWC_Http_ParseResult_data_0224f6d0 target_0224f6d0
#define DWC_Http_ParseResult_data_0224f6d4 target_0224f6d4
#define DWC_Http_ParseResult_data_0224f6d8 target_0224f6d8
/* NAMES END */
typedef unsigned char u8;

#define PTR(p, o) (*(char **)((u8 *)(p) + (o)))

struct FieldBuffer {
    char *data;
    int capacity;
    int length;
};

extern "C" {
void MI_CpuFill8(void *, int, unsigned);
char *strstr(const char *, const char *);
unsigned Strlen_020ab40c(const char *);
int strncmp(const char *, const char *, unsigned);
int DWCi_Http_AddResult(u8 *, FieldBuffer *, const char *, const char *);
extern char target_0224f4fc[];
extern char DWC_Http_ParseResult_data_0224f6bc[];
extern char str_httpresult_0224f6c0[];
extern char DWC_Http_ParseResult_data_0224f6cc[];
extern char target_0224f52c[];
extern char DWC_Http_ParseResult_data_0224f6d0[];
extern char DWC_Http_ParseResult_data_0224f6d4[];
extern char DWC_Http_ParseResult_data_0224f6d8[];
}

extern "C" int DWC_Http_ParseResult(u8 *self, int mode) {
    FieldBuffer buf;
    buf.data = (char *)(self + 0x1a38);
    buf.capacity = 0x20;
    buf.length = 0;
    MI_CpuFill8(self + 0x1a38, 0, 0x100);
    char *text = PTR(self, 0x1a08);
    char *bodyMark = strstr(text, target_0224f4fc);
    if (bodyMark == 0)
        return 0;
    char *end = bodyMark + 4 + Strlen_020ab40c(bodyMark + 4);
    char *status = strstr(text, DWC_Http_ParseResult_data_0224f6bc);
    if (status == 0)
        return 0;
    char saved = status[4];
    status[4] = 0;
    int r = DWCi_Http_AddResult(self, &buf, str_httpresult_0224f6c0, status + 1);
    status[4] = saved;
    if (r != 1)
        return 0;
    if (mode == 1 || strncmp(status + 1, DWC_Http_ParseResult_data_0224f6cc, 3) != 0)
        return 1;

    char *eol = strstr(status + 5, target_0224f52c);
    if (eol == 0)
        return 0;
    char *line = eol + 2;
    while (line[0] != 0xd && line[1] != 0xa) {
        char *colon = strstr(line, DWC_Http_ParseResult_data_0224f6d0);
        if (colon == 0)
            break;
        char c1 = *colon;
        *colon = 0;
        char *value = colon + 2;
        char *lineEnd = strstr(value, target_0224f52c);
        if (lineEnd == 0) {
            *colon = c1;
            break;
        }
        char c2 = *lineEnd;
        *lineEnd = 0;
        if (DWCi_Http_AddResult(self, &buf, line, value) != 1) {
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
        char *eq = strstr(p, DWC_Http_ParseResult_data_0224f6d4);
        if (eq == 0)
            break;
        char c1 = *eq;
        *eq = 0;
        char *value = eq + 1;
        char *sep = strstr(value, DWC_Http_ParseResult_data_0224f6d8);
        if (sep == 0)
            sep = strstr(value, target_0224f52c);
        char c2;
        if (sep != 0) {
            c2 = *sep;
            *sep = 0;
        }
        if (DWCi_Http_AddResult(self, &buf, p, value) != 1) {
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
