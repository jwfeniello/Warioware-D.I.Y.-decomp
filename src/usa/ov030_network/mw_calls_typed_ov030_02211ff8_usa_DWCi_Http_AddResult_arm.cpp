/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_AddResult ov030_02211ff8_usa_DWCi_Http_AddResult
#define strlen target_020ab40c
#define strcpy target_020ab428
#define str_ALLOC_result_entry_i_label target_0224f644
#define str_ALLOC_result_entry_i_value target_0224f664
#define str_FREE_result_entry_i_label target_0224f684
#define str_FREE_result_entry_i_value target_0224f6a0
/* NAMES END */
#include "wwdiy/dwc_core.h"

struct HttpResultList {
  HttpEntry *data;
  int capacity, size;
};

extern "C" unsigned strlen(const char *);
extern "C" char *strcpy(char *, const char *);
extern "C" char str_ALLOC_result_entry_i_label[], str_ALLOC_result_entry_i_value[], str_FREE_result_entry_i_label[],
    str_FREE_result_entry_i_value[];

/* Adds copies of a name and its value to the list; 0 if it is full or
 * there is no memory. */
extern "C" int DWCi_Http_AddResult(HttpWork *http, HttpResultList *list,
                                                      const char *name,
                                                      const char *value) {
  DwcAlloc alloc = http->param.alloc;
  DwcFree release = http->param.release;
  if (list->size > list->capacity)
    return 0;
  list->data[list->size].name = (char *)alloc(str_ALLOC_result_entry_i_label, strlen(name) + 1);
  if (!list->data[list->size].name)
    goto error;
  list->data[list->size].value = (char *)alloc(str_ALLOC_result_entry_i_value, strlen(value) + 1);
  if (!list->data[list->size].value)
    goto error;
  strcpy(list->data[list->size].name, name);
  strcpy(list->data[list->size].value, value);
  ++list->size;
  return 1;
error:
  if (list->data[list->size].name) {
    release(str_FREE_result_entry_i_label, list->data[list->size].name, 0);
    list->data[list->size].name = 0;
  }
  if (list->data[list->size].value) {
    release(str_FREE_result_entry_i_value, list->data[list->size].value, 0);
    list->data[list->size].value = 0;
  }
  return 0;
}
