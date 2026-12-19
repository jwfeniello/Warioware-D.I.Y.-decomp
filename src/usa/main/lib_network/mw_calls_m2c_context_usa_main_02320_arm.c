/* GameSpy: counting XML elements, and reading back from a ghttp buffer. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsXmlCountChildren main_02056cd8_usa_context
#define ghiReadDataFromBuffer main_02057418_usa_context
#define memcpy target_020a8c44
#define ArrayLength target_0204f800
#define ArrayNth target_0204f808
#define gsiXmlUtilTagMatches target_02056c44
/* NAMES END */
#include "wwdiy/gamespy.h"

void memcpy(void *destination, const void *source, unsigned int size);
extern int ArrayLength(GSArray *array);
extern GSXmlElement *ArrayNth(GSArray *array, int index);
extern int gsiXmlUtilTagMatches(const char *tag, GSXmlElement *element);

/* Number of children of the current element with this tag (NULL = any). */
int gsXmlCountChildren(GSXmlReader *reader, const char *tag)
{
    int i;
    int count = 0;

    for (i = reader->elementIndex + 1; i < ArrayLength(reader->elements); i++) {
        GSXmlElement *element = ArrayNth(reader->elements, i);
        if (element->parentIndex == reader->elementIndex) {
            if (tag == 0 || gsiXmlUtilTagMatches(tag, element) != 0)
                count++;
        } else if (element->parentIndex < reader->elementIndex) {
            break;
        }
    }
    return count;
}

/* Copies the next length bytes of a buffer. Returns 0 if it holds fewer bytes
 * in total. */
int ghiReadDataFromBuffer(GHIBuffer *buffer, char *destination, int length)
{
    if (length == 0)
        return 1;
    if (buffer->length < length)
        return 0;
    memcpy(destination, buffer->data + buffer->position, length);
    buffer->position += length;
    return 1;
}
