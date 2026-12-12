/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildTextPrefix main_0200c184_usa_BuildTextPrefix
#define MemCopyBytes target_020a8c44
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
typedef unsigned char u8;
struct Text {
  const u8 *source;
  u8 *buffer;
};
extern "C" {
u8 *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), MemCopyBytes(void *, const void *, unsigned);
int GetUtf8SequenceLength(const u8 *);
}

extern "C" u8 *BuildTextPrefix(Text *text, const u8 *p,
                                                 int count) {
  if (text->buffer) {
    FreeHeapLocked(text->buffer);
    text->buffer = 0;
  }
  text->source = p;
  text->buffer = AllocWithFlags(4096, 0);
  u8 *out = text->buffer;
  *out = 0;
  if (count <= 0)
    return text->buffer;
  while (*p) {
    if (*p == 26) {
      int len = (signed char)p[1];
      MemCopyBytes(out, p, len);
      p += len;
      out += len;
      *out = 0;
    } else {
      int len = GetUtf8SequenceLength(p);
      MemCopyBytes(out, p, len);
      p += len;
      out += len;
      *out = 0;
      if (--count <= 0)
        break;
    }
  }
  return text->buffer;
}
