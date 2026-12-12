/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySelectedRuleFrame ov015_021e02a4_usa_ApplySelectedRuleFrame
#define gSaveManagerHigh target_021cad24
#define GetRuleFrameEntry target_021e1a2c
#define CopyObjectFrameTiles target_0202fd88
#define MarkRuleFrameSelected target_020307e8
#define RefreshRuleFrameIcons target_021e13f8
#define DrawRuleBackgroundPreview target_021e1088
#define UpdateRuleFrameControlVisibility target_021e1954
#define RenderRulePreviewLayers target_021e1860
#define PlaySoundEffect target_02005ba4
#define GetRuleFrameSizeCategory target_021e19c0
#define IsSceneRecordSlotFree target_02030b08
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpritePosition_021dedc4 target_021dedc4
#define RenderRuleFramePreview target_021e15c8
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 pad[200], image[156];
  unsigned short low : 10, priority : 2, high : 4;
  u8 tail[10];
};
struct Frame {
  int object, animation, frame;
  short x, y, w, h, px, py;
};
extern "C" {
extern u8 gSaveManagerHigh[];
extern int target_020c0b68;
Frame *GetRuleFrameEntry(u8 *, int);
int GetRuleFrameSizeCategory(u8 *, int), IsSceneRecordSlotFree(u8 *, int);
void SetControlVisibility(Widget *, int), SetSpriteAnimationIndex(u8 *, short),
    SetSpritePosition_021dedc4(Widget *, short, short),
    RenderRuleFramePreview(u8 *, u8 *, Frame *),
    CopyObjectFrameTiles(u8 *, u8 *, int, int, int), MarkRuleFrameSelected(u8 *, int),
    RefreshRuleFrameIcons(u8 *), DrawRuleBackgroundPreview(u8 *), UpdateRuleFrameControlVisibility(u8 *),
    RenderRulePreviewLayers(u8 *, int), PlaySoundEffect(u8 *, int);
}

extern "C" void ApplySelectedRuleFrame(u8 *s) {
  Frame *f = GetRuleFrameEntry(s, target_020c0b68);
  u8 **owner = (u8 **)(gSaveManagerHigh + 0xb2c);
  CopyObjectFrameTiles(*owner, s + 0x24c8, f->object, f->animation, f->frame);
  MarkRuleFrameSelected(*owner, target_020c0b68);
  RefreshRuleFrameIcons(s);
  DrawRuleBackgroundPreview(s);
  UpdateRuleFrameControlVisibility(s);
  RenderRulePreviewLayers(s, target_020c0b68);
  PlaySoundEffect(s + 0x125ac, 36);
}
