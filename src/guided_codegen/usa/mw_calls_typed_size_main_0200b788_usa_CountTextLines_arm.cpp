/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountTextLines main_0200b788_usa_CountTextLines
#define MeasureTextLine target_0200b678
/* NAMES END */
extern "C" int MeasureTextLine(const void *, int, const char *, const char **);

/* Returns the number of lines in `text`, measuring each with
 * MeasureTextLine to find the next. */
extern "C" int CountTextLines(const void *font, int spacing, const char *text) {
  int lines = 0;
  while (text) {
    MeasureTextLine(font, spacing, text, &text);
    ++lines;
  }
  return lines;
}
