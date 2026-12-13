/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildTextPrefix main_0200c184_usa_BuildTextPrefix
#define MemCopyBytes target_020a8c44
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
u8 *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), MemCopyBytes(void *, const void *, unsigned);
int GetUtf8SequenceLength(const u8 *);
}

/* Copies the first `count` characters of `text` into a new buffer of
 * `message` (freeing the old one), with every tag up to there; tags do not
 * count. Probably for text that appears one character at a time. Returns
 * the copy. */
extern "C" u8 *BuildTextPrefix(MessageText *message, const u8 *text,
                               int count) {
  if (message->text) {
    FreeHeapLocked(message->text);
    message->text = 0;
  }
  message->source = text;
  message->text = AllocWithFlags(MESSAGE_TEXT_SIZE, 0);
  u8 *out = message->text;
  *out = 0;
  if (count <= 0)
    return message->text;
  while (*text) {
    if (*text == TEXT_TAG) {
      int length = (signed char)text[TEXT_TAG_LENGTH];
      MemCopyBytes(out, text, length);
      text += length;
      out += length;
      *out = 0;
    } else {
      int length = GetUtf8SequenceLength(text);
      MemCopyBytes(out, text, length);
      text += length;
      out += length;
      *out = 0;
      if (--count <= 0)
        break;
    }
  }
  return message->text;
}
