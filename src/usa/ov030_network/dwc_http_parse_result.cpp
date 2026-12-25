#include "wwdiy/dwc_core.h"

struct HttpResultList {
    HttpEntry *data;
    int capacity;
    int size;
};

extern "C" {
void MI_CpuFill8(void *, int, unsigned);
char *strstr(const char *, const char *);
unsigned strlen(const char *) __attribute__((pure));
int strncmp(const char *, const char *, unsigned) __attribute__((pure));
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
    char *text;
    char *bodyMark;
    char *end;
    char *status;
    char saved;
    char savedColon;
    char savedEnd;                     /* also the form fields' "&" */
    char *line;
    char *colon;
    char *value;
    char *lineEnd;
    char *equals;
    char *fieldValue;
    char *field;
    char savedEquals;
    char *separator;

    list.data = http->results;
    list.capacity = 0x20;
    list.size = 0;
    MI_CpuFill8(http->results, 0, 0x100);
    text = http->response.base;
    bodyMark = strstr(text, gHttpBlankLine);
    if (bodyMark == 0)
        return 0;
    end = bodyMark + 4 + strlen(bodyMark + 4);
    status = strstr(text, DWC_Http_ParseResult_data_0224f6bc);
    if (status == 0)
        return 0;
    saved = status[4];
    status[4] = 0;
    if (DWCi_Http_AddResult(http, &list, str_httpresult_0224f6c0, status + 1) != 1) {
        status[4] = saved;
        return 0;
    }
    status[4] = saved;
    if (statusOnly == 1 || strncmp(status + 1, DWC_Http_ParseResult_data_0224f6cc, 3) != 0)
        return 1;
    line = strstr(status + 5, gHttpNewline);
    if (line == 0)
        return 0;
    line += 2;
    while (line[0] != 0xd && line[1] != 0xa) {
        colon = strstr(line, DWC_Http_ParseResult_data_0224f6d0);
        if (colon == 0)
            break;
        savedColon = *colon;
        *colon = 0;
        value = colon + 2;
        lineEnd = strstr(value, gHttpNewline);
        if (lineEnd == 0) {
            *colon = savedColon;
            break;
        }
        savedEnd = *lineEnd;
        *lineEnd = 0;
        if (DWCi_Http_AddResult(http, &list, line, value) != 1) {
            *colon = savedColon;
            *lineEnd = savedEnd;
            return 0;
        }
        line = value + strlen(value) + 2;
        *colon = savedColon;
        *lineEnd = savedEnd;
    }
    field = bodyMark + 4;
    while (field < end) {
        equals = strstr(field, DWC_Http_ParseResult_data_0224f6d4);
        if (equals == 0)
            break;
        savedEquals = *equals;
        *equals = 0;
        fieldValue = equals + 1;
        separator = strstr(fieldValue, DWC_Http_ParseResult_data_0224f6d8);
        if (separator == 0)
            separator = strstr(fieldValue, gHttpNewline);
        if (separator != 0) {
            savedEnd = *separator;
            *separator = 0;
        }
        if (DWCi_Http_AddResult(http, &list, field, fieldValue) != 1) {
            *equals = savedEquals;
            if (separator != 0)
                *separator = savedEnd;
            return 0;
        }
        field = fieldValue + strlen(fieldValue) + 1;
        *equals = savedEquals;
        if (separator != 0)
            *separator = savedEnd;
    }
    return 1;
}
