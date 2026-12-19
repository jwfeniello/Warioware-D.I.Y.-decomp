/* GameSpy common: the XML parser's outer loop. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsXmlParseBuffer main_0205511c_usa_ghidra
#define gsiXmlUtilParseElement target_02055260
/* NAMES END */
#include "wwdiy/gamespy.h"

extern int gsiXmlUtilParseElement(GSXmlReader *reader, const char *text, int length,
                                  int *position, int parentIndex);

/* Parses a whole text into the reader's elements; they keep pointing into the
 * text. Returns 0 if it is not well formed. */
int gsXmlParseBuffer(GSXmlReader *reader, const char *text, int length)
{
    int position = 0;

    while (position < length) {
        if (gsiXmlUtilParseElement(reader, text, length, &position, -1) == 0)
            return 0;
    }
    return 1;
}
