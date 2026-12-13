/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindNextHeaderLine ov030_02246144_usa_FindNextHeaderLine
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void target_0224606c(void *, int, int *, int *);
int target_022460c8(void *, int *, int *);
extern u8 target_02256294[];
void target_022472a0(u8 *, u8 *, int);
int target_022471a4(int *, void *, u8 *, int, int);
}
extern "C" int FindNextHeaderLine(void *rsp, int pos,
                                                     int end, int *split) {
  int cr = 0, page, offset;
  if (split)
    *split = -1;
  if (pos < end) {
    target_0224606c(rsp, pos, &page, &offset);
    for (; pos < end; pos++) {
      int ch = target_022460c8(rsp, &page, &offset);
      if (ch == ':' && split && *split < 0)
        *split = pos;
      if (!cr) {
        if (ch == 13)
          cr = 1;
      } else {
        if (ch == 10)
          return pos == end - 1 ? 0 : pos + 1;
        cr = 0;
      }
    }
  }
  return -1;
}
