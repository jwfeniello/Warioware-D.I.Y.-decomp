typedef unsigned char u8;
extern "C" {
extern void *target_021cb850;
extern int target_021a2ba4;
int target_02031458(void *, int, int), target_02030fec(void *, int);
void target_02035d60(void *, int),
    target_021fe128(void *, void *, int, int, int);
}

extern "C" void ov017_021fe09c_usa_RefreshObjectAnimationPreviews(u8 *scene) {
  int *selected;
  u8 *viewBase;
  u8 *dataBase;
  int i;
  void **gameSlot;
  gameSlot = &target_021cb850;
  selected = &target_021a2ba4;
  dataBase = scene + 0x2500;
  viewBase = scene + 0xd370;
  for (i = 0; i < 4; ++i) {
    if (!target_02031458(*gameSlot, *selected, i))
      continue;
    int size = target_02030fec(*gameSlot, *selected);
    u8 *data = dataBase + i * 40;
    target_02035d60(data, size);
    target_021fe128(viewBase + i * 0x170, data, *selected, i, 0);
  }
}