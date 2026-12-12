/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyNameWithAlternateSuffix main_02031a70_usa_CopyNameWithAlternateSuffix
#define Strlen_020ab40c target_020ab40c
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned Strlen_020ab40c(const u8 *);
int GetUtf8SequenceLength(const u8 *);
}

extern "C" void CopyNameWithAlternateSuffix(void *context,
                                                              const u8 *src,
                                                              u8 *dst,
                                                              int cycle) {
  if (!cycle) {
    for (int i = 0; i < 19; i++)
      *dst++ = *src++;
    return;
  }
  unsigned length = Strlen_020ab40c(src);
  if (length >= 3 && (src + length)[-1] >= 143 && (src + length)[-1] < 147 &&
      (src + length)[-2] == 0xdc) {
    for (unsigned i = 0; i < length - 1; i++)
      *dst++ = *src++;
    *dst = *src;
    ++*dst;
    if (*dst >= 147)
      *dst = 143;
    ++dst;
  } else {
    for (int i = 0; i < 9; i++) {
      int bytes = GetUtf8SequenceLength(src);
      if (!bytes)
        break;
      for (int j = 0; j < bytes; j++)
        *dst++ = *src++;
    }
    dst[0] = 0xdc;
    dst[1] = 143;
    dst += 2;
  }
  *dst = 0;
}
