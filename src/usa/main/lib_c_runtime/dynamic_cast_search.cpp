#include "wwdiy/nitro_libs.h"

/* What typeid gives of a type. */
struct TypeInfo {
    u8 *vtable;                    /* 0x00 */
    const char *name;              /* 0x04 */
};

/* A class with one public base class at its start. */
struct SiClassTypeInfo : TypeInfo {
    TypeInfo *base;                /* 0x08 */
};

/* A base class of a class with several, or with a virtual or private one. */
struct BaseClass {
    TypeInfo *type;                /* 0x00 */
    int flags;                     /* 0x04 BASE_*; the offset is in the bits above */
};
#define BASE_VIRTUAL 1
#define BASE_PUBLIC 2

struct VmiClassTypeInfo : TypeInfo {
    int flags;                     /* 0x08 */
    int baseCount;                 /* 0x0C */
    BaseClass bases[1];            /* 0x10 */
};

/* The two words in front of a vtable. */
struct VtableHeader {
    int toWhole;                   /* 0x00 */
    const TypeInfo *type;          /* 0x04 */
};

/* The question of one dynamic_cast, and what was found so far. */
struct CastSearch {
    void *object;                  /* 0x00 the object as the cast got it */
    TypeInfo *from;                /* 0x04 its static type */
    TypeInfo *to;                  /* 0x08 the wanted type */
    void *found;                   /* 0x0C a base of the wanted type */
    u8 foundPublic;                /* 0x10 */
    u8 foundTwice;                 /* 0x11 */
    u8 objectPublic;               /* 0x12 the object is a public base of the whole */
    void *derived;                 /* 0x14 one of the wanted type that contains the object */
    u8 derivedPublic;              /* 0x18 */
    u8 derivedTwice;               /* 0x19 */
    void *inside;                  /* 0x1C the object of the wanted type the search is in */
    u8 publicFromInside;           /* 0x20 */
    u8 publicFromWhole;            /* 0x21 */
};

extern "C" int IsTypeInfoEqual(const TypeInfo *first, const TypeInfo *second);
extern "C" int strcmp(const char *first, const char *second);
extern "C" u8 gVmiClassTypeInfoHeader[];
extern "C" u8 gSiClassTypeInfoHeader[];

/* The function below, which calls itself. */
extern "C" void SearchBaseClass(void *object, TypeInfo *type, CastSearch *search);

/* Whether two vtables belong to the same class. */
static inline bool IsSameClass(const VtableHeader *first, const VtableHeader *second) {
    if (first == second)
        return true;
    if (first) {
        const TypeInfo *firstType = first->type;
        const TypeInfo *secondType = second->type;
        if (firstType)
            return strcmp(firstType->name, secondType->name) == 0;
    }
    return false;
}

/* Goes through `object` of type `type` and all its base classes and notes in
 * `search` where the cast's object and the wanted type are. */
extern "C" void DynamicCastSearch(void *object, TypeInfo *type, CastSearch *search) {
    int i;

    if (search->object == object && IsTypeInfoEqual(search->from, type)) {
        if (search->publicFromWhole)
            search->objectPublic = 1;
        void *inside = search->inside;
        if (inside == 0)
            return;
        if (search->derived == 0)
            search->derived = inside;
        else if (search->derived != inside)
            search->derivedTwice = 1;
        if (search->publicFromInside)
            search->derivedPublic = 1;
        return;
    }

    void *oldInside = search->inside;
    u8 oldFromInside = search->publicFromInside;
    u8 oldFromWhole = search->publicFromWhole;
    if (IsTypeInfoEqual(search->to, type)) {
        if (search->found == 0)
            search->found = object;
        else if (search->found != object)
            search->foundTwice = 1;
        if (search->publicFromWhole)
            search->foundPublic = 1;
        search->inside = object;
        search->publicFromInside = 1;
    }

    VtableHeader *header = (VtableHeader *)type->vtable - 1;
    if (IsSameClass(header, (VtableHeader *)gVmiClassTypeInfoHeader)) {
        int count = ((VmiClassTypeInfo *)type)->baseCount;
        u8 fromInside = search->publicFromInside;
        u8 fromWhole = search->publicFromWhole;
        for (i = 0; i < count; i++) {
            const BaseClass &base = ((VmiClassTypeInfo *)type)->bases[i];
            if (!(base.flags & BASE_PUBLIC)) {
                search->publicFromInside = 0;
                search->publicFromWhole = 0;
            }
            int flags = base.flags;
            u8 *baseObject;
            if (!(flags & BASE_VIRTUAL))
                baseObject = (u8 *)object + (flags >> 8);
            else /* the vtable holds the offset */
                baseObject = (u8 *)object + *(int *)(*(u8 **)object + (flags >> 8));
            SearchBaseClass(baseObject, base.type, search);
            search->publicFromInside = fromInside;
            search->publicFromWhole = fromWhole;
        }
    } else if (IsSameClass(header, (VtableHeader *)gSiClassTypeInfoHeader)) {
        SearchBaseClass(object, ((SiClassTypeInfo *)type)->base, search);
    }

    search->inside = oldInside;
    search->publicFromInside = oldFromInside;
    search->publicFromWhole = oldFromWhole;
}
