typedef unsigned char u8;
extern "C" {
extern u8 target_0219f920[];
void target_0202d360(void *), target_02098dfc(void *), target_02098dc0(void *),
    target_02093140(void *, void (*)(void *), void *, void *, int, int),
    target_020934dc(void *);
int target_02007558(void *), target_02093410(void *);
}

extern "C" int main_0202c054_usa_UpdatePreviewWorker(u8 *p, void *arg) {
  switch (*(int *)(p + 0x28b18)) {
  case 1:
    if ((*(unsigned *)(p + 0x28b64) & 1) != 0 ? 1 : 0)
      break;
    target_02098dfc(p + 0x28b58);
    target_02098dc0(p + 0x28b58);
    target_02093140(p + 0x28ba0, target_0202d360, arg, p + 0x29c60, 0x1000, 18);
    target_020934dc(p + 0x28ba0);
    *(int *)(p + 0x28b18) = 3;
    return 0;
  case 2:
    if (!target_02007558(target_0219f920))
      break;
    target_02093140(p + 0x28ba0, target_0202d360, arg, p + 0x29c60, 0x1000, 18);
    target_020934dc(p + 0x28ba0);
    *(int *)(p + 0x28b18) = 3;
    return 0;
  case 3:
    if (!target_02093410(p + 0x28ba0))
      break;
    *(int *)(p + 0x28b18) = 0;
    return 1;
  default:
    return 1;
  }
  return 0;
}
