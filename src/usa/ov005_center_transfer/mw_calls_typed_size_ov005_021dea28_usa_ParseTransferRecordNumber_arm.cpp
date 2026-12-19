/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ParseNumberText ov005_021dea28_usa_ParseTransferRecordNumber
#define ParseNumberText_data_022039a8 target_022039a8
#define StrToLongBase10 target_020ad0a4
/* NAMES END */
struct Digits {
  char value[9];
};
extern "C" {
extern const Digits ParseNumberText_data_022039a8; /* "0" */
int StrToLongBase10(const char *);
}

/* The decimal number a text starts with, at most 8 digits; 0 without one.
 * Reads the numbers in the store's file names ("WH012_345_..."). */
extern "C" int ParseNumberText(const char *text) {
  Digits digits = ParseNumberText_data_022039a8;
  if (text) {
    int i = 0;
    while (i < 8) {
      char c = *text;
      if (c < '0' || c > '9')
        break;
      digits.value[i++] = c;
      ++text;
    }
    digits.value[i] = 0;
  }
  return StrToLongBase10(digits.value);
}
