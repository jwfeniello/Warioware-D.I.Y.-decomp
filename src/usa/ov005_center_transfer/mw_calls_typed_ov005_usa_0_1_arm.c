/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyWideDigit ov005_021deb70_usa_typed
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
/* Message 0x1F: "0123456789" in full-width characters of three UTF-8 bytes
 * each. */
#define MSG_WIDE_DIGITS 0x1F
extern unsigned char gMessageBank[];
extern signed char *GetMessageString();

/* Writes `digit` (0-9) as a full-width character to `text`. */
void CopyWideDigit(char *text, int digit)
{
  char *digits = GetMessageString(gMessageBank, MSG_WIDE_DIGITS);
  *text = digits[3 * digit];
  text[1] = digits[3 * digit + 1];
  text[2] = digits[3 * digit + 2];
}
