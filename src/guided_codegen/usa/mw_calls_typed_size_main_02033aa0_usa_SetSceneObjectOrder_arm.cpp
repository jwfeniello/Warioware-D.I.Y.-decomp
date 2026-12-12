/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneObjectOrder main_02033aa0_usa_SetSceneObjectOrder
#define GetMicrogameObjectSlotOrder target_02031618
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetMicrogameObjectSlotOrder(u8 *, int), CountActiveMicrogameObjects(u8 *);
}

extern "C" void SetSceneObjectOrder(u8 *scene, u8 *game,
                                                      int value) {
  *(u8 **)(scene + 4) = game;
  *(int *)(scene + 12) = value;
  for (int i = 0; i < 15; i++)
    (scene + i * 280)[0x30] = 0;
  u8 *objects = scene + 0x18;
  for (int i = 0; i < CountActiveMicrogameObjects(game); i++) {
    int obj = GetMicrogameObjectSlotOrder(game, i);
    (objects + obj * 280)[0x18] = i + 1;
  }
}
