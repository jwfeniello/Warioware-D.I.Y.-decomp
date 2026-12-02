typedef unsigned char u8;
extern "C" void target_0201856c(int);

extern "C" int main_0201bebc_usa_GetEncodedRecordSize(void *,
                                                      const u8 *record) {
  unsigned size = 0;
  size += 1;
  switch (*record) {
  case 1:
    size += 1;
    break;
  case 2:
    break;
  case 3:
    size += 4;
    break;
  case 4:
    size += 5;
    break;
  case 5:
    size += 4;
    break;
  case 6:
    size += 4;
    break;
  case 7:
    size += 4;
    break;
  case 8:
    size += 9;
    break;
  case 9:
    size += 9;
    break;
  case 10:
    size += 9;
    break;
  default:
    target_0201856c(3464);
    break;
  }
  return size;
}
