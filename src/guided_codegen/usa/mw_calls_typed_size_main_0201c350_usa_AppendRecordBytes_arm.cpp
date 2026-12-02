typedef unsigned char u8;
extern "C" void target_0201856c(int);

extern "C" int main_0201c350_usa_AppendRecordBytes(void *, u8 *dst,
                                                   unsigned pos, const u8 *data,
                                                   unsigned size) {
  for (unsigned i = 0; i < size; ++i) {
    if (pos >= 24)
      target_0201856c(297);
    if (pos >= 24)
      break;
    dst[pos++] = data[i];
  }
  return pos;
}
