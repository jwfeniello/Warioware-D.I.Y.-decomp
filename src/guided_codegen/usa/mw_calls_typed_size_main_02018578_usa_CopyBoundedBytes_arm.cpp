typedef unsigned char u8;
extern "C" void target_0201856c(int);

extern "C" int main_02018578_usa_CopyBoundedBytes(u8 *source, unsigned length,
                                                  unsigned pos, u8 *out,
                                                  unsigned size) {
  if (pos + size >= length)
    target_0201856c(320);
  for (unsigned i = 0; i < size; ++i) {
    if (pos >= length)
      return pos;
    out[i] = source[pos++];
  }
  return pos;
}
