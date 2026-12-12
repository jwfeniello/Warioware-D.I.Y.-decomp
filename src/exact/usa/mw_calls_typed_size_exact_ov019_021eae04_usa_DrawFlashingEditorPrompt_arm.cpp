/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawFlashingEditorPrompt ov019_021eae04_usa_DrawFlashingEditorPrompt
#define CopyTilemapRectangle target_0200906c
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetObjectNameString target_02031018
#define HasObjectAnimationFrames target_0203099c
#define DrawSpriteText_020376c4 target_020376c4
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[], *target_021cb850;
u8 *GetMessageString(u8 *, int), *GetObjectNameString(u8 *, int, int);
int HasObjectAnimationFrames(u8 *, int, int);
void DrawSpriteText_020376c4(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    SetEntryAnimation(u8 *, int, int);
}
extern "C" {
extern u8 target_020c94f4[], target_021a0b5c[];
void CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    LoadEditorPromptTilemap_021f7b18(u8 *, int), target_021f9724(u8 *);
}

extern "C" void DrawFlashingEditorPrompt(u8 *s, u8 *t) {
  int time = *(int *)(s + 0x10ff4);
  int phase = (time / 4096 >> 2) & 1;
  *(int *)(target_020c94f4 + 0x188) = 1;
  CopyTilemapRectangle(target_021a0b5c, 4, 7, 24, 16, s + 0x2924, 0, 0);
  CopyTilemapRectangle(target_021a0b5c, 4, 7, 24, 13,
                  phase ? s + 0x28e8 : s + 0x28fc, 0, 0);
  if (*(int *)(t + 12) >= 0x14000) {
    LoadEditorPromptTilemap_021f7b18(s, 1);
    target_021f9724(s);
  }
}