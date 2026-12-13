/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Strlen_020ab40c target_020ab40c
#define strcpy target_020ab428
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
extern "C" char target_0224f644[], target_0224f664[], target_0224f684[],
    target_0224f6a0[];
extern "C" int ov030_02211ff8_usa_DWCi_Http_AddResult(u8 *http, Results *r,
                                                      const char *key,
                                                      const char *value) {
  Alloc alloc = *(Alloc *)(http + 0x1010);
  Free release = *(Free *)(http + 0x1014);
  if (r->size > r->capacity)
    return 0;
  r->data[r->size].name = alloc(target_0224f644, Strlen_020ab40c(key) + 1);
  if (!r->data[r->size].name)
    goto error;
  r->data[r->size].value = alloc(target_0224f664, Strlen_020ab40c(value) + 1);
  if (!r->data[r->size].value)
    goto error;
  strcpy(r->data[r->size].name, key);
  strcpy(r->data[r->size].value, value);
  ++r->size;
  return 1;
error:
  if (r->data[r->size].name) {
    release(target_0224f684, r->data[r->size].name, 0);
    r->data[r->size].name = 0;
  }
  if (r->data[r->size].value) {
    release(target_0224f6a0, r->data[r->size].value, 0);
    r->data[r->size].value = 0;
  }
  return 0;
}
