/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStreamBaseVirtual main_02028464_usa_semantic_lines
/* NAMES END */
typedef unsigned int u32;

/* The non-virtual part of a C++ object with a virtual base (0x38 bytes; the
 * virtual base follows at +0x38, see ConstructSceneObject). Every vtable keeps
 * the offset of the virtual base at index -3. */
typedef struct VirtualBaseObject {
    int *vtable;            /* 0x00 */
    u32 baseFields[3];      /* 0x04 cleared by the base-class part */
    u32 field10;            /* 0x10 */
    u32 field14;            /* 0x14 */
    u32 words[8];           /* 0x18 */
} VirtualBaseObject;

/* Table of vtables that a constructor of a class with virtual bases receives
 * (the C++ "VTT"). */
typedef struct ConstructionVtables {
    int *derived;           /* 0x00 this class */
    int *base;              /* 0x04 the base class while it is constructed */
    int *baseVirtualBase;   /* 0x08 the virtual base's vtable meanwhile */
    int *derivedVirtualBase; /* 0x0C the virtual base's vtable at the end */
} ConstructionVtables;

#define VIRTUAL_BASE_OFFSET(vtable) ((vtable)[-3])

/* Constructor body called by ConstructSceneObject after it has built the
 * virtual base: runs the base-class part (vtables from vtt->base, three words
 * cleared), then installs this class's vtables and clears its own fields and
 * the eight words at +0x18. */
void ConstructStreamBaseVirtual(VirtualBaseObject *object, ConstructionVtables *vtt)
{
  int *vtable;
  int i;

  vtable = vtt->base;
  object->vtable = vtable;
  *(int **)((int)object + VIRTUAL_BASE_OFFSET(vtable)) = vtt->baseVirtualBase;
  object->baseFields[0] = 0;
  object->baseFields[1] = 0;
  object->baseFields[2] = 0;
  vtable = vtt->derived;
  object->vtable = vtable;
  *(int **)((int)object + VIRTUAL_BASE_OFFSET(vtable)) = vtt->derivedVirtualBase;
  object->field10 = 0;
  object->field14 = 0;
  /* A for loop compiles differently. */
  i = 0;
  do {
    object->words[i] = 0;
    i++;
  } while (i < 8);
}
