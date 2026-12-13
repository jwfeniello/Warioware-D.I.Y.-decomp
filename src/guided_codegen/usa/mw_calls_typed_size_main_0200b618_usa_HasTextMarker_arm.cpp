/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasTextMarker main_0200b618_usa_HasTextMarker
#define GetUtf8SequenceLength target_020011ec
#define strncpy target_020ab4f0
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
int GetUtf8SequenceLength(const u8 *);
void *strncpy(void *, const void *, unsigned);
}

/* Returns 1 if the tagged text has the marker tag numbered `marker`
 * (TEXT_GROUP_MARKER), else 0. */
extern "C" int HasTextMarker(const u8 *text, int marker) {
  while (*text) {
    if (*text == TEXT_TAG) {
      int length = (signed char)text[TEXT_TAG_LENGTH];
      switch (text[TEXT_TAG_GROUP]) {
      case TEXT_GROUP_MARKER:
        if (text[TEXT_TAG_ARG0] == marker)
          return 1;
        break;
      }
      text += length;
    } else
      text += GetUtf8SequenceLength(text);
  }
  return 0;
}
