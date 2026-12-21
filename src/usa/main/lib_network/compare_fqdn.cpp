/* SSL: comparing host names. */

extern "C" int chars_till_end(const char *);

/* 0 if `name` fits `pattern`, in which a '*' stands for any characters of
 * one part of the name. Used for the name in a certificate. */
extern "C" int compare_fqdn(const char *name, const char *pattern) {
  for (;;) {
    char c, p;
    while ((c = *name++) == (p = *pattern++)) {
      if (c == 0)
        return 0;
    }
    if (p != '*')
      return 1;
    --name;
    int length = chars_till_end(name);
    int suffix = chars_till_end(pattern);
    if (suffix > length)
      return 1;
    name += length - suffix;
  }
}
