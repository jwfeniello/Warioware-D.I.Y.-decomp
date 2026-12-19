/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatFriendCodeText ov005_021decc0_usa_glyph_copy
#define CallAndReturnNonZero target_020265e0
#define GetTransferContext_020263b8 target_020263b8
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#define FRIEND_CODE_DIGITS 12
extern int *GetTransferContext_020263b8();
extern int CallAndReturnNonZero();
extern signed char *GetMessageString();
extern unsigned char gMessageBank[];

/* Writes a friend key (64 bits, in two words) as the 12 full-width digits
 * of a friend code; message 0x1F holds the digits, three bytes each.
 * CallAndReturnNonZero probably prints the key in ASCII. */
void FormatFriendCodeText(signed char *text, int keyLow, int keyHigh)
{
  char digit;
  signed char *wideDigits;
  int i;
  int byte;
  char code[16];

  wideDigits = (signed char *)GetMessageString(((unsigned int)gMessageBank), 0x1f);
  GetTransferContext_020263b8();
  CallAndReturnNonZero((int)code, keyLow, keyHigh);
  i = 0;
  do {
    digit = code[i];
    byte = 0;
    do {
      text[byte + i * 3] = wideDigits[byte + (digit + -'0') * 3];
      byte = byte + 1;
    } while (byte < 3);
    i = i + 1;
  } while (i < FRIEND_CODE_DIGITS);
  text[FRIEND_CODE_DIGITS * 3] = 0;
  return;
}
