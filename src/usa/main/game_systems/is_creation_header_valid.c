#include "wwdiy/save.h"

extern int gCreationMagic;                 /* "DSMIO_S" */
int strncmp();

#define OLDEST_VERSION 0x10                /* versions up to this one are refused */

/* Whether a buffer holds a creation: the magic and the two versions. */
int IsCreationHeaderValid(CreationHeader *creation) {
    if (strncmp(creation->magic, &gCreationMagic, 8) != 0) {
        return 0;
    }
    if (creation->version <= OLDEST_VERSION) {
        return 0;
    }
    if (creation->version2 > OLDEST_VERSION) {
        return 1;
    }
    return 0;
}
