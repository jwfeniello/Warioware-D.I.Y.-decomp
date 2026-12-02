typedef unsigned char u8;
extern "C" {
int target_020011ec(const u8 *);
void target_0200b544(const u8 **);
void *target_020ab4f0(void *, const void *, unsigned);
}

extern "C" int main_0200b4f0_usa_CountTextCharacters(const u8 *text) {
  int count = 0;
  while (*(const signed char *)text) {
    target_0200b544(&text);
    text += target_020011ec(text);
    count++;
  }
  return count;
}
