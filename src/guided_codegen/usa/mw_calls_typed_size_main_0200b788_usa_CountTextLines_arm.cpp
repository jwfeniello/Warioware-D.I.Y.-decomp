extern "C" int target_0200b678(const void *, int, const char *, const char **);

extern "C" int main_0200b788_usa_CountTextLines(const void *font, int spacing,
                                                const char *text) {
  int lines = 0;
  while (text) {
    target_0200b678(font, spacing, text, &text);
    ++lines;
  }
  return lines;
}
