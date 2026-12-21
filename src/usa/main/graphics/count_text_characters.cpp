#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
int GetUtf8SequenceLength(const u8 *);
void SkipTextTag(const u8 **);
}

/* Returns the number of characters in a tagged text: a tag before a
 * character is skipped, each UTF-8 sequence counts once. */
extern "C" int CountTextCharacters(const u8 *text) {
  int count = 0;
  while (*(const signed char *)text) {
    SkipTextTag(&text);
    text += GetUtf8SequenceLength(text);
    count++;
  }
  return count;
}
