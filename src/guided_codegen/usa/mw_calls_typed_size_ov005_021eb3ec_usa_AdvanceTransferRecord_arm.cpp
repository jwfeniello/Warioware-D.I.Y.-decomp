typedef unsigned char u8;
class Scene;
typedef void (Scene::*Callback)();
extern "C" {
extern Callback target_02204fa0[];
extern u8 *target_021a2b90;
void target_021f0c44(u8 *);
int target_022014c8(u8 *, u8 *);
}

extern "C" void ov005_021eb3ec_usa_AdvanceTransferRecord(u8 *s) {
  int index = *(int *)(target_021a2b90 + 0xf94);
  if (index < *(int *)(target_021a2b90 + 0x1738)) {
    if (!target_022014c8(s, (target_021a2b90 + 0x189c) + index * 221)) {
      target_021f0c44(s);
    } else {
      ++*(int *)(target_021a2b90 + 0xf94);
      if (*(int *)(target_021a2b90 + 0xf94) <
          *(int *)(target_021a2b90 + 0x1738)) {
        *(Callback *)(s + 0x2588) = target_02204fa0[365];
        return;
      }
    }
  }
  *(int *)(target_021a2b90 + 0xf94) = 0;
  *(Callback *)(s + 0x2588) = target_02204fa0[364];
}
