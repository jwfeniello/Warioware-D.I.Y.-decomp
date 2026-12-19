/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Http_AddResult ov030_02211ff8_usa_DWCi_Http_AddResult
#define Strlen_020ab40c target_020ab40c
#define strcpy target_020ab428
#define str_ALLOC_result_entry_i_label target_0224f644
#define str_ALLOC_result_entry_i_value target_0224f664
#define str_FREE_result_entry_i_label target_0224f684
#define str_FREE_result_entry_i_value target_0224f6a0
/* NAMES END */
typedef unsigned char u8;
typedef char *(*Alloc)(const char *, unsigned);
typedef void (*Free)(const char *, void *, int);
struct Pair {
  char *name, *value;
};
struct Results {
  Pair *data;
  int capacity, size;
};
extern "C" unsigned Strlen_020ab40c(const char *);
extern "C" char *strcpy(char *, const char *);
extern "C" char str_ALLOC_result_entry_i_label[], str_ALLOC_result_entry_i_value[], str_FREE_result_entry_i_label[],
    str_FREE_result_entry_i_value[];
extern "C" int DWCi_Http_AddResult(u8 *http, Results *r,
                                                      const char *key,
                                                      const char *value) {
  Alloc alloc = *(Alloc *)(http + 0x1010);
  Free release = *(Free *)(http + 0x1014);
  if (r->size > r->capacity)
    return 0;
  r->data[r->size].name = alloc(str_ALLOC_result_entry_i_label, Strlen_020ab40c(key) + 1);
  if (!r->data[r->size].name)
    goto error;
  r->data[r->size].value = alloc(str_ALLOC_result_entry_i_value, Strlen_020ab40c(value) + 1);
  if (!r->data[r->size].value)
    goto error;
  strcpy(r->data[r->size].name, key);
  strcpy(r->data[r->size].value, value);
  ++r->size;
  return 1;
error:
  if (r->data[r->size].name) {
    release(str_FREE_result_entry_i_label, r->data[r->size].name, 0);
    r->data[r->size].name = 0;
  }
  if (r->data[r->size].value) {
    release(str_FREE_result_entry_i_value, r->data[r->size].value, 0);
    r->data[r->size].value = 0;
  }
  return 0;
}
