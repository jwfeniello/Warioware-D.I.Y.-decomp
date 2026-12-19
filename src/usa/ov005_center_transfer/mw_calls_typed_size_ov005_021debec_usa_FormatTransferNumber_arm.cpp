/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatNumberText ov005_021debec_usa_FormatTransferNumber
#define SplitNumberIntoDigits target_021de7d4
#define CopyWideSpace target_021debb4
#define CopyWideDigit target_021deb70
/* NAMES END */
extern "C" {
void SplitNumberIntoDigits(unsigned *digits, unsigned count, unsigned number),
    CopyWideSpace(char *), CopyWideDigit(char *, unsigned digit);
}

/* Writes a number of up to `count` digits (at most 10) as text, with ASCII
 * or full-width digits, and clears the rest of the buffer. Leading zeros
 * are left out or, with `pad`, become full-width spaces. */
extern "C" void FormatNumberText(char *text, unsigned capacity, unsigned value, unsigned count,
                                     bool pad, bool ascii) {
  int leading;
  char *end;
  unsigned digits[10];
  if (count > 10) {
    text[0] = 0;
  } else {
    end = text + capacity;
    leading = 1;
    SplitNumberIntoDigits(digits, count, value);
    for (unsigned i = 0; i < count && text < end; i++) {
      if (!(digits[count - 1 - i]) && leading && i != count - 1) {
        if (pad) {
          CopyWideSpace(text);
          text += 3;
        }
      } else {
        if (ascii)
          *text++ = '0' + (digits[count - 1 - i]);
        else {
          CopyWideDigit(text, (digits[count - 1 - i]));
          text += 3;
        }
        leading = 0;
      }
    }
    if (text >= end)
      text = end - 1;
    while (text < end)
      *text++ = 0;
  }
}
