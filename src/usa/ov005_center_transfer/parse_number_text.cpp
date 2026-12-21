struct Digits {
  char value[9];
};
extern "C" {
extern const Digits ParseNumberText_data_022039a8; /* "0" */
int atoi(const char *);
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
  return atoi(digits.value);
}
