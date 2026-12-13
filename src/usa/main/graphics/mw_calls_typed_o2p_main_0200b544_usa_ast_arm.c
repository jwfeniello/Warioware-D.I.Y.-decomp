/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SkipTextTag main_0200b544_usa_ast
/* NAMES END */
#include "wwdiy/widget.h"

/* If *text is at a tag, moves it past the tag and returns 1; otherwise
 * returns 0. */
int SkipTextTag(char **text)
{
  char *length;
  if (**text == TEXT_TAG)
  {
    length = ++*text;
    *text = length + *length;
    return 1;
  }
  return 0;
}
