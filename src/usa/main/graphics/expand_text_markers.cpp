#include "wwdiy/widget.h"
typedef unsigned char u8;
extern "C" {
u8 *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), memcpy(void *, const void *, unsigned);
int GetUtf8SequenceLength(const u8 *);
}
extern "C" {
unsigned strlen(const u8 *);
u8 *strcpy(u8 *, const u8 *);
void *strncpy(void *, const void *, unsigned);
}

/* Copies `text` into a new buffer of `message` (freeing the old one), with
 * each marker tag n replaced by the string args[n]; markers without an
 * argument are dropped, other tags are copied as they are. Returns the
 * copy. */
extern "C" u8 *ExpandTextMarkers(MessageText *message, const u8 *text) {
  if (message->text) {
    FreeHeapLocked(message->text);
    message->text = 0;
  }
  message->source = text;
  u8 *out = message->text = AllocWithFlags(MESSAGE_TEXT_SIZE, 0);
  *out = 0;
  while (*text) {
    if (*text == TEXT_TAG) {
      const u8 *tag = text;
      int length = (signed char)text[TEXT_TAG_LENGTH];
      text += length;
      if (tag[TEXT_TAG_GROUP] == TEXT_GROUP_MARKER) {
        int index = tag[TEXT_TAG_ARG0];
        if (index >= 0 && index < MESSAGE_ARGS && message->args[index]) {
          strcpy(out, message->args[index]);
          out += strlen(message->args[index]);
          *out = 0;
        }
      } else {
        memcpy(out, tag, length);
        out += length;
        *out = 0;
      }
    } else {
      int length = GetUtf8SequenceLength(text);
      strncpy(out, text, length);
      text += length;
      out += length;
      *out = 0;
    }
  }
  return message->text;
}
