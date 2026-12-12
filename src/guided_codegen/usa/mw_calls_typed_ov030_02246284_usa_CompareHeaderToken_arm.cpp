/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareHeaderToken ov030_02246284_usa_CompareHeaderToken
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void target_0224606c(void *, int, int *, int *);
int target_022460c8(void *, int *, int *);
extern u8 target_02256294[];
void target_022472a0(u8 *, u8 *, int);
int target_022471a4(int *, void *, u8 *, int, int);
}
extern "C" int CompareHeaderToken(void *rsp, int pos,
                                                     int end,
                                                     signed char *token,
                                                     int delim) {
  int page, offset;
  if (pos < end) {
    target_0224606c(rsp, pos, &page, &offset);
    int ch = target_022460c8(rsp, &page, &offset);
    while ((ch >= 'A' && ch <= 'Z' ? ch + 32 : ch) ==
           (*token >= 'A' && *token <= 'Z' ? *token + 32 : *token)) {
      if (!*token || *token == ' ' || *token == delim || pos == end - 1)
        return 0;
      ch = target_022460c8(rsp, &page, &offset);
      ++pos;
      ++token;
    }
  }
  return -1;
}
