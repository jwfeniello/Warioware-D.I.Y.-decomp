struct Vector {
  void *data;
  unsigned size, capacity;
};
extern "C" {
extern char target_020c04f0[];
void target_020aaedc(const char *), target_020a78d0();
}

extern "C" int main_0200db7c_usa_GetKeyframeVectorCapacity(Vector *v,
                                                           unsigned extra) {
  unsigned cap = v->capacity;
  if (extra > 0x15555555 - cap) {
    target_020aaedc(target_020c04f0);
    target_020a78d0();
  }
  if (cap < 0x071c71c7) {
    unsigned part = 3 * (cap + 1) / 5;
    return cap + *(part < extra ? &extra : &part);
  }
  if (cap < 2 * 0x071c71c7) {
    unsigned part = (cap + 1) / 2;
    return cap + *(extra > part ? &extra : &part);
  }
  return 0x15555555;
}
