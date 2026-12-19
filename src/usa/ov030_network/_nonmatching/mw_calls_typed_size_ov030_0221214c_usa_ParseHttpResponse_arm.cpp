/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_ParseResult ov030_0221214c_usa_ParseHttpResponse
#define strstr target_020ab7b4
#define strlen target_020ab40c
#define DWCi_Http_AddResult target_02211ff8
#define gHttpNewline target_0224f52c
#define MI_CpuFill8 target_0209561c
#define strncmp target_020ab684
#define gHttpBlankLine target_0224f4fc
#define DWC_Http_ParseResult_data_0224f6bc target_0224f6bc
#define str_httpresult_0224f6c0 target_0224f6c0
#define DWC_Http_ParseResult_data_0224f6cc target_0224f6cc
#define DWC_Http_ParseResult_data_0224f6d0 target_0224f6d0
#define DWC_Http_ParseResult_data_0224f6d4 target_0224f6d4
#define DWC_Http_ParseResult_data_0224f6d8 target_0224f6d8
/* NAMES END */
#include "wwdiy/dwc_core.h"

struct HttpResultList {
    HttpEntry *data;
    int capacity;
    int size;
};

extern "C" {
void MI_CpuFill8(void *, int, unsigned);
char *strstr(const char *, const char *);
unsigned strlen(const char *);
int strncmp(const char *, const char *, unsigned);
int DWCi_Http_AddResult(HttpWork *, HttpResultList *, const char *, const char *);
extern char gHttpBlankLine[];                          /* "\r\n\r\n" */
extern char gHttpNewline[];                            /* "\r\n" */
extern char DWC_Http_ParseResult_data_0224f6bc[];      /* " " */
extern char str_httpresult_0224f6c0[];
extern char DWC_Http_ParseResult_data_0224f6cc[];      /* "200" */
extern char DWC_Http_ParseResult_data_0224f6d0[];      /* ": " */
extern char DWC_Http_ParseResult_data_0224f6d4[];      /* "=" */
extern char DWC_Http_ParseResult_data_0224f6d8[];      /* "&" */
}

/* Splits the answer into http->results: the status code as "httpresult",
 * the header lines and, if it is "200", the form fields of the body.
 * statusOnly 1 stops after the status. Returns 0 if it is malformed. */
extern "C" int DWC_Http_ParseResult(HttpWork *http, int statusOnly) {
    HttpResultList list;
    list.data = http->results;
    list.capacity = 0x20;
    list.size = 0;
    MI_CpuFill8(http->results, 0, 0x100);
    char *text = http->response.base;
    char *bodyMark = strstr(text, gHttpBlankLine);
    if (bodyMark == 0)
        return 0;
    char *end = bodyMark + 4 + strlen(bodyMark + 4);
    char *status = strstr(text, DWC_Http_ParseResult_data_0224f6bc);
    if (status == 0)
        return 0;
    char saved = status[4];
    status[4] = 0;
    int added = DWCi_Http_AddResult(http, &list, str_httpresult_0224f6c0, status + 1);
    status[4] = saved;
    if (added != 1)
        return 0;
    if (statusOnly == 1 || strncmp(status + 1, DWC_Http_ParseResult_data_0224f6cc, 3) != 0)
        return 1;
    char *lineBreak = strstr(status + 5, gHttpNewline);
    if (lineBreak == 0)
        return 0;
    char *line = lineBreak + 2;
    while (line[0] != 0xd && line[1] != 0xa) {
        char *colon = strstr(line, DWC_Http_ParseResult_data_0224f6d0);
        if (colon == 0)
            break;
        char savedColon = *colon;
        *colon = 0;
        char *value = colon + 2;
        char *lineEnd = strstr(value, gHttpNewline);
        if (lineEnd == 0) {
            *colon = savedColon;
            break;
        }
        char savedEnd = *lineEnd;
        *lineEnd = 0;
        if (DWCi_Http_AddResult(http, &list, line, value) != 1) {
            *colon = savedColon;
            *lineEnd = savedEnd;
            return 0;
        }
        unsigned length = strlen(value);
        *colon = savedColon;
        *lineEnd = savedEnd;
        line = value + length + 2;
    }
    char *field = bodyMark + 4;
    while (field < end) {
        char *equals = strstr(field, DWC_Http_ParseResult_data_0224f6d4);
        if (equals == 0)
            break;
        char savedEquals = *equals;
        *equals = 0;
        char *value = equals + 1;
        char *separator = strstr(value, DWC_Http_ParseResult_data_0224f6d8);
        if (separator == 0)
            separator = strstr(value, gHttpNewline);
        char savedSeparator;
        if (separator != 0) {
            savedSeparator = *separator;
            *separator = 0;
        }
        if (DWCi_Http_AddResult(http, &list, field, value) != 1) {
            *equals = savedEquals;
            if (separator != 0)
                *separator = savedSeparator;
            return 0;
        }
        unsigned length = strlen(value);
        *equals = savedEquals;
        if (separator != 0)
            *separator = savedSeparator;
        field = value + length + 1;
    }
    return 1;
}
