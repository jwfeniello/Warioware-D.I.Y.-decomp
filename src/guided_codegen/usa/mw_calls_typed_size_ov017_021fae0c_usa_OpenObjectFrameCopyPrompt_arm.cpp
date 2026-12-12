/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenObjectFrameCopyPrompt ov017_021fae0c_usa_OpenObjectFrameCopyPrompt
#define SetControlVisibility target_0200ea20
#define SetMessageArg target_0200c250
#define CheckEditorLessonObjectives target_02206ca4
#define GetObjectAnimationByte target_02030fec
#define RenderResizedFramePreview_021fde64 target_021fde64
#define ShowObjectAnimationFrames target_021ff4e0
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define CloseControlIfOpen target_0200e4a4
#define InitTextStringBuffer target_0200c034
#define ExpandTextMarkers target_0200c084
#define OpenObjectFrameCopyPrompt_02038b48 target_02038b48
#define FreeTextStringBuffer target_0200c05c
#define ConfigurePromptActions_02038290 target_02038290
#define ClearObjectNameEntry target_02030f94
#define GetObjectNameString target_02031018
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
struct Text {
  int header;
  u8 *buffer;
  u8 rest[68];
};
extern "C" {
extern CB target_02205524[], target_020bfc00;
extern u8 target_021cad24[], CheckEditorLessonObjectives[], target_021a0ad0[],
    target_02206dac[], target_021a0b0c[], target_021a2760[];
extern int target_021a2c64, target_021a2ba4;
u8 GetObjectAnimationByte(u8 *, int);
void RenderResizedFramePreview_021fde64(u8 *, int), ShowObjectAnimationFrames(u8 *, int),
    LoadTwoResources(u8 *), LoadScreenTilemap(u8 *, u8 *, int, int),
    FillTilemapRange(u8 *, int), SetControlVisibility(u8 *, int),
    CloseControlIfOpen(u8 *), InitTextStringBuffer(Text *),
    SetMessageArg(Text *, int, u8 *), ExpandTextMarkers(Text *, u8 *),
    OpenObjectFrameCopyPrompt_02038b48(u8 *, u8 *, u8 *, int), FreeTextStringBuffer(Text *),
    ConfigurePromptActions_02038290(u8 *, int, CB, CB, CB, CB, CB);
u8 *ClearObjectNameEntry(u8 *, int), *GetObjectNameString(u8 *, int, int),
    *GetMessageString(u8 *, int);
}

extern "C" void OpenObjectFrameCopyPrompt(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  scene[88] &= ~128;
  int size = GetObjectAnimationByte(*owner, target_021a2c64);
  *(int *)(scene + 0xfbd4) = target_021a2ba4;
  RenderResizedFramePreview_021fde64(scene, size);
  ShowObjectAnimationFrames(scene, size);
  LoadTwoResources(CheckEditorLessonObjectives);
  LoadScreenTilemap(target_021a0ad0, target_02206dac, 0, 0);
  FillTilemapRange(target_021a0b0c, 0);
  SetControlVisibility(scene + 0x2678, 0);
  SetControlVisibility(scene + 0x35b0, 0);
  SetControlVisibility(scene + 0x8a28, 0);
  CloseControlIfOpen(scene + 0x3160);
  Text text;
  InitTextStringBuffer(&text);
  SetMessageArg(&text, 2, ClearObjectNameEntry(*owner, target_021a2ba4));
  SetMessageArg(
      &text, 3,
      GetObjectNameString(*owner, target_021a2ba4, *(int *)(scene + 0xfbd0)));
  ExpandTextMarkers(&text, GetMessageString(target_021a2760, 0x100000));
  OpenObjectFrameCopyPrompt_02038b48(scene, text.buffer, scene + 0x2604, 512);
  CB p53, p27, p102, p104;
  p104 = target_02205524[104];
  p104.encodedThisAdjustment -= 112;
  p102 = target_02205524[102];
  p102.encodedThisAdjustment -= 112;
  p27 = target_02205524[27];
  p27.encodedThisAdjustment -= 112;
  p53 = target_02205524[53];
  p53.encodedThisAdjustment -= 112;
  ConfigurePromptActions_02038290(scene, 0, p53, p27, p102, p104, target_020bfc00);
  FreeTextStringBuffer(&text);
}
