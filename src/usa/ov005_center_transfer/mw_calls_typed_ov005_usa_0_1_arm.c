/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyWideDigit ov005_021deb70_usa_typed
#define GetMessageString target_0200c3cc
/* NAMES END */
/* Copies one full-width digit: message 0x1F is "0123456789" in full-width
 * characters of three UTF-8 bytes. */
extern signed char *GetMessageString();
void CopyWideDigit(char *text, int digit)
{
  char *digits = GetMessageString((int)((void *)0x21A2760u) /* gMessageBank */, 0x1F);
  *text = digits[3 * digit];
  text[1] = digits[3 * digit + 1];
  text[2] = digits[3 * digit + 2];
}
