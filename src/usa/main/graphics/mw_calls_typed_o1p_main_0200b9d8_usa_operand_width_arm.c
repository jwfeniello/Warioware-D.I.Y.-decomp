/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTextColorTag main_0200b9d8_usa_operand_width
/* NAMES END */
#include "wwdiy/widget.h"

/* Byte `field` of the tag (TEXT_TAG_GROUP etc.), from info->text, which
 * is at the length byte. */
#define TAG(field) tag[(field) - TEXT_TAG_LENGTH]

/* Tag callback of the text drawing: moves past the tag, and for a colour
 * tag (group TEXT_GROUP_COLOR, ARG0 0) sets the drawing colour from
 * colour code ARG2: 0, 2, 3 and 4 give colours 2, 5, 8 and 11. */
void HandleTextColorTag(int c, TextTagInfo *info)
{
  const unsigned char *tag;

  if ( c == TEXT_TAG )
  {
    tag = info->text;
    info->text = (tag + TAG(TEXT_TAG_LENGTH)) - 1;
    if ( TAG(TEXT_TAG_GROUP) == TEXT_GROUP_COLOR && TAG(TEXT_TAG_ARG0) == 0 )
    {
      switch ( TAG(TEXT_TAG_ARG2) )
      {
        case 0u:
          info->color = 2;
          break;
        case 2u:
          info->color = 5;
          break;
        case 3u:
          info->color = 8;
          break;
        case 4u:
          info->color = 11;
          break;
        default:
          return;
      }
    }
  }
}
