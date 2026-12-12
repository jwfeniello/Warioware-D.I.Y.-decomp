/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGraphicsEditorTool ov017_021e78b4_usa_SelectGraphicsEditorTool
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
#define PlaySoundEffect target_02005ba4
#define MoveGraphicsToolHighlight target_021e7b9c
#define BuildRotatedStampImage target_021f0180
#define PositionGraphicsToolCursor_021f3650 target_021f3650
#define PositionGraphicsToolCursor_021f36b8 target_021f36b8
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
struct Flag {
  u8 active : 1, rest : 7;
};
extern "C" {
extern short target_021a2b78, target_02200d3c[], target_02200a7c[];
extern unsigned target_021a2bb4;
extern int target_021a2c94;
void ApplyGraphicsSelection(u8 *), FinishGraphicsToolStep_021f4ea4(u8 *), target_021efc38(u8 *, int),
    BuildRotatedStampImage(u8 *, int), SetEntryAnimation(u8 *, int, int),
    SetSpriteAnimationIndex(u8 *, int), PositionGraphicsToolCursor_021f35e0(u8 *),
    PlaySoundEffect(u8 *, int), MoveGraphicsToolHighlight(u8 *, u8 *),
    PositionGraphicsToolCursor_021f3650(u8 *), PositionGraphicsToolCursor_021f36b8(u8 *), SetControlVisibility(u8 *, int);
}

extern "C" void SelectGraphicsEditorTool(u8 *scene) {
  ApplyGraphicsSelection(scene);
  FinishGraphicsToolStep_021f4ea4(scene);
  *(int *)(scene + 0x1cd94) = 0;
  target_021a2b78 = *(short *)(scene + 0x6622);
  target_021a2bb4 = *(unsigned *)(scene + 0x1ddf4);
  target_021efc38(scene, 24);
  int margin = (target_021a2c94 == 2 || target_021a2c94 == 5) ? 1 : 2;
  if (*(unsigned *)(scene + 0x1ddf4) <
      (*(unsigned *)(scene + 0x2534) >> 1) - margin) {
    scene[0x9684] &= ~1;
  } else {
    SetEntryAnimation(scene + 0x9658, 0, 0);
    SetSpriteAnimationIndex(scene + 0x9720, 95);
    ((Flag *)(scene + 0x9684))->active = !scene[0x1cd9c];
  }
  PositionGraphicsToolCursor_021f35e0(scene);
  PlaySoundEffect(scene + 0x2b64, target_02200d3c[target_021a2b78 * 32]);
  MoveGraphicsToolHighlight(scene, scene + 0x6634 + *(short *)(scene + 0x6622) * 372);
}
