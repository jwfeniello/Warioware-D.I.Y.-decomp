/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyNameWithCyclingSuffix main_02031964_usa_CopyNameWithCyclingSuffix
#define Strlen_020ab40c target_020ab40c
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned Strlen_020ab40c(const u8 *);
int GetUtf8SequenceLength(const u8 *);
}

/* The names are UTF-8. The suffix is a two-byte character U+0700-U+070E
 * (bytes 0xdc, 0x80-0x8e): fifteen values that the copies step through,
 * probably number glyphs of the game's font. */
#define NAME_SIZE 19              /* bytes copied as they are */
#define SUFFIX_LEAD 0xdc
#define SUFFIX_FIRST 128
#define SUFFIX_END 143
#define KEPT_CHARACTERS 8         /* characters kept before a new suffix */

/* Copies the name `src` to `dst` (`context` is unused). With `cycle` 0 the
 * NAME_SIZE bytes are copied as they are. Otherwise a name of two bytes or
 * more that already ends in a suffix gets the next suffix value (wrapping
 * after the last); any other name is cut to its first KEPT_CHARACTERS
 * characters and gets the first suffix. */
extern "C" void CopyNameWithCyclingSuffix(void *context, const u8 *src, u8 *dst,
                                        int cycle) {
  if (!cycle) {
    for (int i = 0; i < NAME_SIZE; i++)
      *dst++ = *src++;
    return;
  }
  unsigned length = Strlen_020ab40c(src);
  if (length >= 2 && (src + length)[-1] >= SUFFIX_FIRST && (src + length)[-1] < SUFFIX_END &&
      (src + length)[-2] == SUFFIX_LEAD) {
    for (unsigned i = 0; i < length - 1; i++)
      *dst++ = *src++;
    *dst = *src;
    ++*dst;
    if (*dst >= SUFFIX_END)
      *dst = SUFFIX_FIRST;
    ++dst;
  } else {
    for (int i = 0; i < KEPT_CHARACTERS; i++) {
      int bytes = GetUtf8SequenceLength(src);
      if (!bytes)
        break;
      for (int j = 0; j < bytes; j++)
        *dst++ = *src++;
    }
    dst[0] = SUFFIX_LEAD;
    dst[1] = SUFFIX_FIRST;
    dst += 2;
  }
  *dst = 0;
}
