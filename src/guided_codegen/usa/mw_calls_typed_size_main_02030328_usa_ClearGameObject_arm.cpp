/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearGameObject main_02030328_usa_ClearGameObject
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int IsObjectSlotUsed(u8 *, int), GetObjectAnimationByte16(u8 *, int, int);
void target_02031728(u8 *);
}

extern "C" int ClearGameObject(u8 *game, int object) {
  if (!IsObjectSlotUsed(game, object))
    return 0;
  u8 *entry = game + object * 0x88;
  int i;
  entry[0xb105] = 0;
  for (i = 0; i < 4; i++)
    (game + object * 0x88 + i * 28)[0xb11a] = 0;
  (game + object * 0x88)[0xb189] = 0;
  (game + object * 0x88)[0xb18a] = 0;
  target_02031728(game);
  return 1;
}
