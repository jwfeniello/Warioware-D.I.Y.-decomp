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
