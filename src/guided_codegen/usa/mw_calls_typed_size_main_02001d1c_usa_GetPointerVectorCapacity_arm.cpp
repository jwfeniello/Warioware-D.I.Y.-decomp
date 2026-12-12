/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetPointerVectorCapacity main_02001d1c_usa_GetPointerVectorCapacity
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
/* NAMES END */
struct Vector {
  void *data;
  unsigned size, capacity;
};
extern "C" {
extern char target_020bfd68[];
void Printf(const char *), AbortProgram();
}

extern "C" int GetPointerVectorCapacity(Vector *v,
                                                          unsigned extra) {
  unsigned cap = v->capacity;
  if (extra > 0x3fffffff - cap) {
    Printf(target_020bfd68);
    AbortProgram();
  }
  if (cap < 0x15555555) {
    unsigned part = 3 * (cap + 1) / 5;
    return cap + *(part < extra ? &extra : &part);
  }
  if (cap < 2 * 0x15555555) {
    unsigned part = (cap + 1) / 2;
    return cap + *(extra > part ? &extra : &part);
  }
  return 0x3fffffff;
}
