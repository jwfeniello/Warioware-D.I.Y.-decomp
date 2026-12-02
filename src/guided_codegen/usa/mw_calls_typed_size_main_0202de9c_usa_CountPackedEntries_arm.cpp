typedef unsigned char u8;
extern "C" int target_0202d690(const u8 *, int, int);

extern "C" int main_0202de9c_usa_CountPackedEntries(const u8 *data) {
  int i;
  for (i = 0; i < 6; i++) {
    if (!target_0202d690(data + i, 0, 4))
      break;
  }
  return i;
}
