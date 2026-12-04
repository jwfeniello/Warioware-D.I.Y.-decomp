typedef signed char s8;
typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
void target_020315fc(u8 *, int, int), target_021e872c(u8 *, u8 *);
int target_020313b4(u8 *);
}

extern "C" void ov019_021e86a4_usa_ApplyEditorObjectOrder(u8 *s, u8 *w) {
  u8 **data = &target_021cb850;
  for (int i = 0; i < 15; i++)
    target_020315fc(*data, i, (s8)s[0x2b74d + i]);
  for (int i = 0; i < target_020313b4(*data); i++) {
    int idx = (s8)s[0x2b74d + i];
    (*data + idx)[0xe606] = i;
  }
  target_021e872c(s, w);
}