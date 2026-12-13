/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyUppercaseMessage main_0200c404_usa_CopyUppercaseMessage
#define GetMessageString target_0200c3cc
#define strncpy target_020ab4f0
/* NAMES END */
#include "wwdiy/widget.h"
extern "C" {
const char *GetMessageString(MessageBank *, int);
char *strncpy(char *, const char *, unsigned);
}

/* Second bytes of the UTF-8 letters U+00C0-U+00FF (lead byte 0xC3) and
 * U+0140-U+017F (0xC5). */
#define UTF8_LATIN1 0xc3
#define UTF8_LATIN_EXT 0xc5

/* Copies message `id` into `out` (at most size - 1 bytes) in capitals:
 * ASCII a-z, and the UTF-8 letters o-circumflex, o-diaeresis and u-grave to
 * u-diaeresis; the second byte of U+0153 (oe) is lowered by 16, which
 * gives U+0143, not U+0152. Returns `out`, or 0 when the message is
 * missing or size is 0. */
extern "C" char *CopyUppercaseMessage(MessageBank *banks, char *out,
                                      unsigned size, int id) {
  const char *text = GetMessageString(banks, id);
  if (!text)
    return 0;
  if (!size)
    return 0;
  strncpy(out, text, size - 1);
  for (char *p = out; *p; ++p) {
    int ch = *p;
    if (ch >= 'a' && ch <= 'z')
      *p = ch - ('a' - 'A');
    else if (ch == UTF8_LATIN1) {
      int next = p[1];
      if (next == 0xb4 || next == 0xb6 || (unsigned)(next - 0xb9) <= 3)
        p[1] = next - 32;
    } else if (ch == UTF8_LATIN_EXT && p[1] == 0x93)
      p[1] -= 16;
  }
  return out;
}
