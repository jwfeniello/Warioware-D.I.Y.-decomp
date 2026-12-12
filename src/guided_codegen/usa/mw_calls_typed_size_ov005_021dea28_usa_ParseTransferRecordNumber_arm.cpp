/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ParseTransferRecordNumber ov005_021dea28_usa_ParseTransferRecordNumber
#define StrToLongBase10 target_020ad0a4
/* NAMES END */
struct Digits {
  char value[9];
};
extern "C" {
extern const Digits target_022039a8;
int StrToLongBase10(const char *);
}

extern "C" int ParseTransferRecordNumber(const char *text) {
  Digits digits = target_022039a8;
  if (text) {
    int i = 0;
    while (i < 8) {
      char c = *text;
      if (c < 48 || c > 57)
        break;
      digits.value[i++] = c;
      ++text;
    }
    digits.value[i] = 0;
  }
  return StrToLongBase10(digits.value);
}
