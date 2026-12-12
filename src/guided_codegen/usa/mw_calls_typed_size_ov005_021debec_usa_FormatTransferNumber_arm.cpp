/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatTransferNumber ov005_021debec_usa_FormatTransferNumber
#define SplitNumberIntoDigits target_021de7d4
#define CopyNumberSeparatorString target_021debb4
#define CopyTransferThreeCharCode target_021deb70
/* NAMES END */
extern "C" {
void SplitNumberIntoDigits(unsigned *, unsigned, unsigned), CopyNumberSeparatorString(char *),
    CopyTransferThreeCharCode(char *, unsigned);
}

extern "C" void FormatTransferNumber(char *dst,
                                                        unsigned capacity,
                                                        unsigned value,
                                                        unsigned count,
                                                        bool pad, bool ascii) {
  int leading;
  char *end;
  unsigned digits[10];
  if (count > 10) {
    dst[0] = 0;
  } else {
    end = dst + capacity;
    leading = 1;
    SplitNumberIntoDigits(digits, count, value);
    for (unsigned i = 0; i < count && dst < end; i++) {
      if (!(digits[count - 1 - i]) && leading && i != count - 1) {
        if (pad) {
          CopyNumberSeparatorString(dst);
          dst += 3;
        }
      } else {
        if (ascii)
          *dst++ = 48 + (digits[count - 1 - i]);
        else {
          CopyTransferThreeCharCode(dst, (digits[count - 1 - i]));
          dst += 3;
        }
        leading = 0;
      }
    }
    if (dst >= end)
      dst = end - 1;
    while (dst < end)
      *dst++ = 0;
  }
}
