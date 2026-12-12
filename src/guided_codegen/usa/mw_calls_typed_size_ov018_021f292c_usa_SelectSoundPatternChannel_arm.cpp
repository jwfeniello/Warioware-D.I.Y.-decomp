/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundPatternChannel ov018_021f292c_usa_SelectSoundPatternChannel
#define SetEntryAnimation target_02011960
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
/* NAMES END */

typedef unsigned char u8;
extern "C" {
void MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int),
    SetEntryAnimation(u8 *, int, int), SetSpriteAnimationIndex(u8 *, int),
    PlaySoundEffect(u8 *, int);
}
extern "C" void SelectSoundPatternChannel(u8 *editor,
                                                             u8 *control) {
  if (*(int *)(editor + 0x209ec) == control[0xbc])
    return;
  *(int *)(editor + 0x209ec) = control[0xbc];
  MoveWidgetToAbsolutePositionAlt(editor + 0x19854, *(short *)(control + 0x14),
                  *(short *)(control + 0x16), 8, 4);
  if (*(int *)(editor + 0x209ec) != 4)
    SetEntryAnimation(editor + 0x19e14, 0, 0);
  else
    SetEntryAnimation(editor + 0x19e14, 0, 3);
  if (editor[0x1c5d2]) {
    SetSpriteAnimationIndex(editor + 0xddbc, 176);
    *(short *)(editor + 0xdd0a) = *(int *)(editor + 0x209ec) * 20 + 70;
  }
  PlaySoundEffect(editor + 0x25a0, 14);
}
