/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExpandTextMarkers main_0200c084_usa_ExpandTextMarkers
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define MemCopyBytes target_020a8c44
#define GetUtf8SequenceLength target_020011ec
#define Strlen_020ab40c target_020ab40c
#define strcpy target_020ab428
#define strncpy target_020ab4f0
/* NAMES END */
typedef unsigned char u8;
struct Text {
  const u8 *source;
  u8 *buffer;
  const u8 *replacements[17];
};
extern "C" {
u8 *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), MemCopyBytes(void *, const void *, unsigned);
int GetUtf8SequenceLength(const u8 *);
}
extern "C" {
unsigned Strlen_020ab40c(const u8 *);
u8 *strcpy(u8 *, const u8 *);
void *strncpy(void *, const void *, unsigned);
}

extern "C" u8 *ExpandTextMarkers(Text *text, const u8 *p) {
  if (text->buffer) {
    FreeHeapLocked(text->buffer);
    text->buffer = 0;
  }
  text->source = p;
  u8 *out = text->buffer = AllocWithFlags(4096, 0);
  *out = 0;
  while (*p) {
    if (*p == 26) {
      const u8 *code = p;
      int len = (signed char)p[1];
      p += len;
      if (code[2] == 254) {
        int index = code[3];
        if (index >= 0 && index < 17 && text->replacements[index]) {
          strcpy(out, text->replacements[index]);
          out += Strlen_020ab40c(text->replacements[index]);
          *out = 0;
        }
      } else {
        MemCopyBytes(out, code, len);
        out += len;
        *out = 0;
      }
    } else {
      int len = GetUtf8SequenceLength(p);
      strncpy(out, p, len);
      p += len;
      out += len;
      *out = 0;
    }
  }
  return text->buffer;
}
