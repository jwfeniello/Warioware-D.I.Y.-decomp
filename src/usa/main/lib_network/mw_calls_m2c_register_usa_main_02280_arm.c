/* GameSpy common: the XML reader. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsXmlCreateStreamReader main_0205508c_usa_m2c_register
#define ArrayNew target_0204f760
#define gsifree target_0205122c
#define ArrayFree target_0204f7b8
#define gsimalloc target_020511fc
#define gsXmlMoveToStart target_02056620
#define gsiXmlUtilElementFree target_020551f0
#define gsiXmlUtilAttributeFree target_020551f4
/* NAMES END */
#include "wwdiy/gamespy.h"

void ArrayFree(GSArray *array);
GSArray *ArrayNew(int elementSize, int count, void (*freeElement)(void *));
void *gsimalloc(unsigned int size);
void gsifree(void *memory);
void gsXmlMoveToStart(GSXmlReader *reader);
void gsiXmlUtilElementFree(void *element);
void gsiXmlUtilAttributeFree(void *attribute);

/* Creates an empty reader; NULL without memory. */
GSXmlReader *gsXmlCreateStreamReader(void)
{
    GSXmlReader *reader = gsimalloc(sizeof(GSXmlReader));

    if (reader == 0)
        return 0;
    reader->elements = ArrayNew(sizeof(GSXmlElement), 32, gsiXmlUtilElementFree);
    if (reader->elements == 0) {
        gsifree(reader);
        return 0;
    }
    reader->attributes = ArrayNew(sizeof(GSXmlAttribute), 16, gsiXmlUtilAttributeFree);
    if (reader->attributes == 0) {
        ArrayFree(reader->elements);
        gsifree(reader);
        return 0;
    }
    gsXmlMoveToStart(reader);
    return reader;
}
