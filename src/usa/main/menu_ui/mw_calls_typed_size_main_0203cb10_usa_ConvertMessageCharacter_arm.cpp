/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvertMessageCharacter_0203cb10 main_0203cb10_usa_ConvertMessageCharacter
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int);
}

/* Two strings of the message bank of the same length: a character found
 * in FROM_MESSAGE is replaced by the character at the same place in
 * TO_MESSAGE. Probably a keyboard key that switches a character to a
 * variant (such as an accented or small form); the strings' contents
 * were not checked. */
#define FROM_MESSAGE 33
#define TO_MESSAGE 32

/* Replaces the 3-byte character cell `ch` by its partner in message
 * 32 if message 33 contains it; returns 1 if it did. The keyboard is
 * not used. */
extern "C" int ConvertMessageCharacter_0203cb10(Keyboard *, u8 *ch) {
  u8 *from = GetMessageString(gMessageBank, FROM_MESSAGE);
  u8 *to = GetMessageString(gMessageBank, TO_MESSAGE);
  for (int i = 0; from[i]; i += KEYBOARD_CELL_BYTES) {
    u8 *entry = from + i;
    if (ch[0] == entry[0] && ch[1] == entry[1] && ch[2] == entry[2]) {
      ch[0] = to[i + 0];
      ch[1] = to[i + 1];
      ch[2] = to[i + 2];
      return 1;
    }
  }
  return 0;
}
