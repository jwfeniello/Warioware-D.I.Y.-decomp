#include "wwdiy/decls/main_graphics.h"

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
