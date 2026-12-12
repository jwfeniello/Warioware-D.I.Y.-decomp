/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectObjectAnimationMode ov017_021ed8f8_usa_SelectObjectAnimationMode
#define GetObjectAnimationByte15 target_020310a4
#define SetObjectAnimationByte target_02031070
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ApplySpriteOnce target_02005bbc
#define SetWidgetTextFromTable target_02037c78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UpdateGraphicsMenuObjects target_021f3ae8
#define ResetAnimationTimer target_021f4238
#define SetAnimationSpeedIcon target_021f4334
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern void *target_021cb850;
extern int target_021a2bcc, target_021a2c8c;
int GetObjectAnimationByte15(void *, int, int);
void SetObjectAnimationByte(void *, int, int, int), PlaySoundEffect(void *, int),
    StopSoundHandle_02005be0(void *, int), ApplySpriteOnce(void *, int),
    SetWidgetTextFromTable(u8 *, u8 *, int),
    MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int), UpdateGraphicsMenuObjects(u8 *, int),
    ResetAnimationTimer(u8 *), SetAnimationSpeedIcon(u8 *);
}

extern "C" void SelectObjectAnimationMode(u8 *s,
                                                             u8 *choice) {
  void **gameSlot = &target_021cb850;
  unsigned mode = choice[0xbc];
  int current = GetObjectAnimationByte15(*gameSlot, target_021a2bcc, target_021a2c8c);
  if (current == mode)
    return;
  u8 *item = *(u8 **)(choice + 4);
  PlaySoundEffect(s + 0x2b64, 5);
  StopSoundHandle_02005be0(s + 0x2b6c, 0);
  ApplySpriteOnce(s + 0x2b6c, *(short *)(item + 20));
  SetWidgetTextFromTable(s, choice, 0);
  SetObjectAnimationByte(*gameSlot, target_021a2bcc, target_021a2c8c, choice[0xbc]);
  u8 *selected = s + 0x14008 + choice[0xbc] * 0x170;
  MoveWidgetToAbsolutePositionAlt(s + 0x14738, *(short *)(selected + 20),
                  *(short *)(selected + 22), 8, 4);
  UpdateGraphicsMenuObjects(s, 0);
  ResetAnimationTimer(s);
  SetAnimationSpeedIcon(s);
}
