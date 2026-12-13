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
#include "wwdiy/widget.h"
typedef unsigned char u8;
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
          out += Strlen_020ab40c(message->args[index]);
          *out = 0;
        }
      } else {
        MemCopyBytes(out, tag, length);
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
