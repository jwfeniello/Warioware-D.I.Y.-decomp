
typedef unsigned char u8;
extern "C" int main_02029f0c_usa_CountOccupiedEntries(u8 *base, int row) {
  int count;
  int i;
  u8 *items;
  items = base + row * 95;
  count = 0;
  i = 0;
  do {
    int value = (items + i)[0x950];
    ++i;
    if (value != 0 && value != 3)
      ++count;
  } while (i < 90);
  return count;
}
