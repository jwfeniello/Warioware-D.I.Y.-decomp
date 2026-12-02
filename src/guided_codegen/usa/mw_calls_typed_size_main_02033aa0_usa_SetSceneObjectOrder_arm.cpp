typedef unsigned char u8;
extern "C" {
int target_02031618(u8 *, int), target_020313b4(u8 *);
}

extern "C" void main_02033aa0_usa_SetSceneObjectOrder(u8 *scene, u8 *game,
                                                      int value) {
  *(u8 **)(scene + 4) = game;
  *(int *)(scene + 12) = value;
  for (int i = 0; i < 15; i++)
    (scene + i * 280)[0x30] = 0;
  u8 *objects = scene + 0x18;
  for (int i = 0; i < target_020313b4(game); i++) {
    int obj = target_02031618(game, i);
    (objects + obj * 280)[0x18] = i + 1;
  }
}
