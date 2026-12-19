/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __dynamic_cast main_020b6384_usa_DynamicCast
#define DynamicCastSearch target_020b6154
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The question of one dynamic_cast, and what DynamicCastSearch found. */
struct CastSearch {
    void *object;                  /* 0x00 */
    void *from;                    /* 0x04 */
    void *to;                      /* 0x08 */
    void *found;                   /* 0x0C an object of the wanted type beside this one */
    bool foundPublic;              /* 0x10 */
    bool foundTwice;               /* 0x11 */
    bool objectPublic;             /* 0x12 */
    void *derived;                 /* 0x14 one of the wanted type that contains this one */
    bool derivedPublic;            /* 0x18 */
    bool derivedTwice;             /* 0x19 */
    void *inside;                  /* 0x1C */
    bool publicFromInside;         /* 0x20 */
    bool publicFromWhole;          /* 0x21 */
};

extern "C" void DynamicCastSearch(void *object, void *type, CastSearch *search);

/* dynamic_cast: the object as `to`, or NULL if it is none. The two words in
 * front of the vtable are the distance to the whole object and its type. */
extern "C" void *__dynamic_cast(u8 *object, void *from, void *to, int hint) {
    int *vtableHeader = *(int **)object - 2;

    if (!vtableHeader[1]) {
        return NULL;
    }
    CastSearch search;
    search.object = object;
    search.from = from;
    search.to = to;
    search.found = NULL;
    search.foundPublic = false;
    search.foundTwice = false;
    search.objectPublic = false;
    search.derived = NULL;
    search.derivedPublic = false;
    search.derivedTwice = false;
    search.inside = NULL;
    search.publicFromInside = false;
    search.publicFromWhole = true;
    DynamicCastSearch(object + vtableHeader[0], (void *)vtableHeader[1], &search);
    if (search.derived && search.derivedPublic && !search.derivedTwice) {
        return search.derived;
    }
    if (search.found && search.foundPublic && search.objectPublic && !search.foundTwice) {
        return search.found;
    }
    return NULL;
}
