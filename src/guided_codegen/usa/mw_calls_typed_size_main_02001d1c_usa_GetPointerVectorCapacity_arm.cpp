struct Vector {
  void *data;
  unsigned size, capacity;
};
extern "C" {
extern char target_020bfd68[];
void target_020aaedc(const char *), target_020a78d0();
}

extern "C" int main_02001d1c_usa_GetPointerVectorCapacity(Vector *v,
                                                          unsigned extra) {
  unsigned cap = v->capacity;
  if (extra > 0x3fffffff - cap) {
    target_020aaedc(target_020bfd68);
    target_020a78d0();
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
