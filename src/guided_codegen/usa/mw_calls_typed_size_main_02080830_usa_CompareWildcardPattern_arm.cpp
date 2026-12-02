extern "C" int target_0208080c(const char *);
extern "C" int main_02080830_usa_CompareWildcardPattern(const char *text,
                                                        const char *pattern) {
  for (;;) {
    char c, p;
    while ((c = *text++) == (p = *pattern++)) {
      if (c == 0)
        return 0;
    }
    if (p != '*')
      return 1;
    --text;
    int length = target_0208080c(text);
    int suffix = target_0208080c(pattern);
    if (suffix > length)
      return 1;
    text += length - suffix;
  }
}
