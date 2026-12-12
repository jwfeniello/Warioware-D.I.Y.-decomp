/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTextUntilMarker main_0200b574_usa_CopyTextUntilMarker
#define strncpy target_020ab4f0
#define GetUtf8SequenceLength target_020011ec
#define SkipTextControlCode_0200b544 target_0200b544
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetUtf8SequenceLength(const u8 *);
void SkipTextControlCode_0200b544(const u8 **);
void *strncpy(void *, const void *, unsigned);
}

extern "C" u8 *CopyTextUntilMarker(u8 *out, const u8 *p,
                                                     int tag) {
  u8 *start = out;
  *out = 0;
  while (*p) {
    if (*p == 26) {
      int len = (signed char)p[1];
      switch (p[2]) {
      case 254:
        if (p[3] == tag)
          return start;
        break;
      }
      strncpy(out, p, len);
      p += len;
      out += len;
      *out = 0;
    } else {
      int len = GetUtf8SequenceLength(p);
      strncpy(out, p, len);
      p += len;
      out += len;
      *out = 0;
    }
  }
  return start;
}
