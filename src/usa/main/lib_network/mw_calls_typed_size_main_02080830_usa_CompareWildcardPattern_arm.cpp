/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define compare_fqdn main_02080830_usa_CompareWildcardPattern
#define chars_till_end target_0208080c
/* NAMES END */
extern "C" int chars_till_end(const char *);
extern "C" int compare_fqdn(const char *text,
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
    int length = chars_till_end(text);
    int suffix = chars_till_end(pattern);
    if (suffix > length)
      return 1;
    text += length - suffix;
  }
}
