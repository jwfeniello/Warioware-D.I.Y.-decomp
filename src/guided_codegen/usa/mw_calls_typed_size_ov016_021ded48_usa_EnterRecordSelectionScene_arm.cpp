/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterRecordSelectionScene ov016_021ded48_usa_EnterRecordSelectionScene
#define CallInitializeScenePromptControls target_0203566c
#define CalculateRecordRating target_021f2800
#define GenerateRecordPreviewAndCode target_020307fc
#define InitRecordFromProfile target_02031fb0
#define InitRecordSelectionEntry target_02032178
#define LoadSceneRecordSelections target_021e0464
#define InitSceneSelectionScreen target_021e2f24
#define ShowControlWithParams target_02012198
#define SetRecordSelectionSceneMode target_021e28bc
#define NextMicrogameRandomValue target_01ff8024
#define GetLatestDate target_0202d3c4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_01ffe200[], target_021a2d24[], target_021cad24[],
    target_020c0b54[], *target_021cb850;
extern int target_021a2c24, target_021a2c90;
void CallInitializeScenePromptControls(u8 *), CalculateRecordRating(u8 *),
    GenerateRecordPreviewAndCode(u8 *, int, int, int), InitRecordFromProfile(u8 *, int, int, int),
    InitRecordSelectionEntry(u8 *, int, int, int), LoadSceneRecordSelections(u8 *),
    target_021df020(u8 *), InitSceneSelectionScreen(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), SetRecordSelectionSceneMode(u8 *, int);
int NextMicrogameRandomValue(u8 *), GetLatestDate();
}

extern "C" void EnterRecordSelectionScene(u8 *s) {
  CallInitializeScenePromptControls(s);
  u8 *data = target_021a2d24;
  int time = NextMicrogameRandomValue(target_01ffe200);
  bool alt = target_021a2c24 == 3 || target_021a2c24 == 2;
  int record = alt ? ((int *)(data + 0x6c8))[target_021a2c90]
                   : ((int *)(data + 0x6bc))[target_021a2c90];
  int level = GetLatestDate();
  switch (target_021a2c90) {
  case 0: {
    u8 **slot = &target_021cb850;
    if (!(*slot)[165])
      CalculateRecordRating((*slot));
    GenerateRecordPreviewAndCode((*slot), record, time, level);
    break;
  }
  case 1:
    InitRecordFromProfile(*(u8 **)(target_021cad24 + 0xb2c), record, time, level);
    break;
  case 2:
    InitRecordSelectionEntry(*(u8 **)(target_021cad24 + 0xb2c), record, time, level);
    break;
  }
  LoadSceneRecordSelections(s);
  if (target_021a2c24 != 2) {
    target_021df020(s);
    InitSceneSelectionScreen(s, *target_020c0b54);
    ShowControlWithParams(s + 0xc2d4, 1, 16, 1, 1);
    *(MemberCallbackRecord *)(s + 0xc388) = target_020bfc00;
  } else
    SetRecordSelectionSceneMode(s, 0);
}
