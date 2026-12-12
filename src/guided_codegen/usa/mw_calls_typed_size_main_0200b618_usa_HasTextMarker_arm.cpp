/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasTextMarker main_0200b618_usa_HasTextMarker
#define GetUtf8SequenceLength target_020011ec
#define SkipTextControlCode_0200b544 target_0200b544
#define strncpy target_020ab4f0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetUtf8SequenceLength(const u8 *);
void SkipTextControlCode_0200b544(const u8 **);
void *strncpy(void *, const void *, unsigned);
}

extern "C" int HasTextMarker(const u8 *p, int tag) {
  while (*p) {
    if (*p == 26) {
      int length = (signed char)p[1];
      switch (p[2]) {
      case 254:
        if (p[3] == tag)
          return 1;
        break;
      }
      p += length;
    } else
      p += GetUtf8SequenceLength(p);
  }
  return 0;
}
