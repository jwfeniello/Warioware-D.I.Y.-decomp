/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DynamicCastSearch main_020b6154_usa_DynamicCastSearch
#define IsTypeInfoEqual target_020b6080
#define strcmp target_020ab570
#define gVmiClassTypeInfoHeader target_020c87d8
#define gSiClassTypeInfoHeader target_020c87e8
/* NAMES END */
#include "wwdiy/nitro_libs.h"

struct TypeInfo {
    void **vtable;
    const char *name;
};

/* The question of one dynamic_cast, and what was found so far. */
struct CastSearch {
    void *object;                  /* 0x00 the object as the cast got it */
    void *from;                    /* 0x04 its static type */
    void *to;                      /* 0x08 the wanted type */
    void *found;                   /* 0x0C a base of the wanted type */
    u8 foundPublic;                /* 0x10 */
    u8 foundTwice;                 /* 0x11 */
    u8 objectPublic;               /* 0x12 the object is a public base of the whole */
    u8 unused13;
    void *derived;                 /* 0x14 one of the wanted type that contains the object */
    u8 derivedPublic;              /* 0x18 */
    u8 derivedTwice;               /* 0x19 */
    u8 unused1a[2];
    void *inside;                  /* 0x1C the object of the wanted type the search is in */
    u8 publicFromInside;           /* 0x20 */
    u8 publicFromWhole;            /* 0x21 */
};

extern "C" int IsTypeInfoEqual(void *first, void *second);
extern "C" int strcmp(const char *first, const char *second);
extern "C" void DynamicCastSearch(void *object, int *type, CastSearch *search);
extern "C" u8 gVmiClassTypeInfoHeader[];
extern "C" u8 gSiClassTypeInfoHeader[];

/* Whether a type record is of this kind: its vtable, whose header starts with
 * the type of the record's own class, is the same or has the same name. */
#define SAME_KIND(header, kind) \
    ((header) == (TypeInfo *)(kind) \
         ? 1 \
         : ((header) != 0 && (header)->name != 0) \
               ? (strcmp(*(const char **)((header)->name + 4), \
                         *(const char **)(((TypeInfo *)(kind))->name + 4)) == 0) \
               : 0)

/* Flags of a base class; its offset is in the bits above. */
#define BASE_VIRTUAL 1
#define BASE_PUBLIC 2

/* Goes through `object` of type `type` and all its base classes and notes in
 * `search` where the cast's object and the wanted type are. */
extern "C" void DynamicCastSearch(void *object, int *type, CastSearch *search)
{
    if (search->object == object && IsTypeInfoEqual(search->from, type)) {
        if (search->publicFromWhole) search->objectPublic = 1;
        void *inside = search->inside;
        if (inside == 0) return;
        if (search->derived == 0) search->derived = inside;
        else if (search->derived != inside) search->derivedTwice = 1;
        if (search->publicFromInside) search->derivedPublic = 1;
        return;
    }
    void *oldInside = search->inside;
    u8 oldFromInside = search->publicFromInside;
    u8 oldFromWhole = search->publicFromWhole;
    if (IsTypeInfoEqual(search->to, type)) {
        if (search->found == 0) search->found = object;
        else if (search->found != object) search->foundTwice = 1;
        if (search->publicFromWhole) search->foundPublic = 1;
        search->inside = object;
        search->publicFromInside = 1;
    }
    TypeInfo *header = (TypeInfo *)((u8 *)type[0] - 8);
    if (SAME_KIND(header, gVmiClassTypeInfoHeader)) {
        /* any number of base classes */
        int count = type[3];
        u8 fromInside = search->publicFromInside;
        u8 fromWhole = search->publicFromWhole;
        int *base = type + 4;
        for (int i = 0; i < count; i++, base += 2) {
            if (!(base[1] & BASE_PUBLIC)) { search->publicFromInside = 0; search->publicFromWhole = 0; }
            int flags = base[1];
            u8 *baseObject;
            if (!(flags & BASE_VIRTUAL)) baseObject = (u8 *)object + (flags >> 8);
            else baseObject = (u8 *)object + *(int *)(*(u8 **)object + (flags >> 8));
            DynamicCastSearch(baseObject, (int *)base[0], search);
            search->publicFromInside = fromInside;
            search->publicFromWhole = fromWhole;
        }
    } else if (SAME_KIND(header, gSiClassTypeInfoHeader)) {
        /* one public base class at the start of the object */
        DynamicCastSearch(object, (int *)type[2], search);
    }
    search->inside = oldInside;
    search->publicFromInside = oldFromInside;
    search->publicFromWhole = oldFromWhole;
}
