typedef unsigned char u8;
extern "C" {
int target_0202324c(u8 *);
void target_02020b8c(int);
}

extern "C" int main_02022e04_usa_IsSessionModeReady(u8 *s) {
  int expected = 1;
  switch (*(int *)(s + 20)) {
  case 0:
    break;
  case 1:
    expected = 2;
    break;
  default:
    target_02020b8c(0xc4e);
  }
  if (!s[0xf60] && *(int *)(s + 0xf20) == 3 && expected == target_0202324c(s))
    return 1;
  return 0;
}
