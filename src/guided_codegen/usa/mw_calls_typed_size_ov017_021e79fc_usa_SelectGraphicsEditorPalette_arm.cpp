/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectGraphicsEditorPalette ov017_021e79fc_usa_SelectGraphicsEditorPalette
#define PlaySoundEffect target_02005ba4
#define MoveGraphicsToolHighlight target_021e7b9c
#define BuildRotatedStampImage target_021f0180
#define SetSpriteAnimationIndex target_0200aa2c
#define PositionGraphicsToolCursor_021f3650 target_021f3650
#define PositionGraphicsToolCursor_021f36b8 target_021f36b8
#define SetControlVisibility target_0200ea20
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SetEntryAnimation target_02011960
#define PositionGraphicsToolCursor_021f35e0 target_021f35e0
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
extern "C" void target_021f0d50(u8 *, int);

extern "C" void SelectGraphicsEditorPalette(u8 *scene) {
  switch (*(short *)(scene + 0x2c62)) {
  case 6: {
    *(short *)(scene + 0x1de08) = *(short *)(scene + 0x7cd2);
    *(int *)(scene + 0x1de0c) = *(int *)(scene + 0x1de10);
    BuildRotatedStampImage(scene, 24);
    int active = 0;
    if (!scene[0x1cd9c]) {
      int special = target_021a2c94 == 2 || target_021a2c94 == 5;
      if (*(short *)(scene + 0x49ce) == 4 - (!special))
        active = 1;
    }
    if (active)
      SetSpriteAnimationIndex(scene + 0x9720, 97);
    scene[0x9684] = (scene[0x9684] & ~1) | (active & 1);
    PositionGraphicsToolCursor_021f3650(scene);
    PlaySoundEffect(scene + 0x2b64,
                    target_02200a7c[*(short *)(scene + 0x1de08) * 32]);
    MoveGraphicsToolHighlight(scene, scene + 0x7ce4 + *(short *)(scene + 0x7cd2) * 372);
    SetControlVisibility(scene + 0xe158, 0);
    break;
  }
  case 7:
    *(short *)(scene + 0x1de20) = *(short *)(scene + 0x7cd2);
    *(int *)(scene + 0x1de24) = *(int *)(scene + 0x1de28);
    target_021f0d50(scene, 24);
    PositionGraphicsToolCursor_021f36b8(scene);
    PlaySoundEffect(scene + 0x2b64,
                    target_02200a7c[*(short *)(scene + 0x1de20) * 32]);
    MoveGraphicsToolHighlight(scene, scene + 0x7ce4 + *(short *)(scene + 0x7cd2) * 372);
    break;
  }
}
