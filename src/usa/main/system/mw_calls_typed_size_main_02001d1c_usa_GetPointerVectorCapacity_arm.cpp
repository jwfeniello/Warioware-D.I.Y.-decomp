/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetPointerVectorCapacity main_02001d1c_usa_GetPointerVectorCapacity
#define gVectorLengthErrorText target_020bfd68
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
/* NAMES END */
#include "wwdiy/system.h"
extern "C" {
extern char gVectorLengthErrorText[];     /* the vector length error message */
void Printf(const char *), AbortProgram();
}

/* The capacity a pointer vector grows to when it needs `extra` more
 * elements (MSL std::vector growth): the current capacity plus the larger
 * of `extra` and 60% of (capacity + 1), or 50% once the capacity is a
 * third of the maximum, and the maximum after that. Aborts when the
 * result would pass POINTER_VECTOR_MAX. The larger value is picked through
 * pointers, as the retail code does (std::max on references). */
extern "C" int GetPointerVectorCapacity(PointerVector *vector, unsigned extra) {
  unsigned capacity = vector->capacity;
  if (extra > POINTER_VECTOR_MAX - capacity) {
    Printf(gVectorLengthErrorText);
    AbortProgram();
  }
  if (capacity < POINTER_VECTOR_MAX / 3) {
    unsigned part = 3 * (capacity + 1) / 5;
    return capacity + *(part < extra ? &extra : &part);
  }
  if (capacity < 2 * (POINTER_VECTOR_MAX / 3)) {
    unsigned part = (capacity + 1) / 2;
    return capacity + *(extra > part ? &extra : &part);
  }
  return POINTER_VECTOR_MAX;
}
