/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTextUntilMarker main_0200b574_usa_CopyTextUntilMarker
#define strncpy target_020ab4f0
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
int GetUtf8SequenceLength(const u8 *);
void *strncpy(void *, const void *, unsigned);
}

/* Copies tagged text from `text` to `out` up to the marker tag numbered
 * `marker` (TEXT_GROUP_MARKER), or the whole text when there is none, and
 * returns `out`. Tags are copied whole; `out` stays terminated after each
 * piece. */
extern "C" u8 *CopyTextUntilMarker(u8 *out, const u8 *text, int marker) {
  u8 *start = out;
  *out = 0;
  while (*text) {
    if (*text == TEXT_TAG) {
      int length = (signed char)text[TEXT_TAG_LENGTH];
      switch (text[TEXT_TAG_GROUP]) {
      case TEXT_GROUP_MARKER:
        if (text[TEXT_TAG_ARG0] == marker)
          return start;
        break;
      }
      strncpy(out, text, length);
      text += length;
      out += length;
      *out = 0;
    } else {
      int length = GetUtf8SequenceLength(text);
      strncpy(out, text, length);
      text += length;
      out += length;
      *out = 0;
    }
  }
  return start;
}
