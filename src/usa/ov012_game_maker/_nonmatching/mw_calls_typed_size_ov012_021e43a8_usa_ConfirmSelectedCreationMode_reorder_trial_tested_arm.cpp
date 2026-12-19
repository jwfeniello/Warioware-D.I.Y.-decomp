/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StoreMakerGameLength ov012_021e43a8_usa_ConfirmSelectedCreationMode_v6
#define gMakerCallbacks target_021ecd00
#define gNoCallback target_020bfc00
#define gSaveWriteRecord target_021cb850
#define gMessageBank target_021a2760
#define gBgLayers target_021a0ad0
#define GetMessageString target_0200c3cc
#define HasExtendedRuleTime target_02030de4
#define ShowPromptSingleA target_02038514
#define SetControlVisibility target_0200ea20
#define RestoreMakerPanels target_021e3f2c
#define FillTilemapRange target_02008e20
#define SizePromptToText target_020388fc
#define gSaveManagerHigh target_021cad24
#define gMakerArtItem target_021a2ca8
#define gMakerObject target_021a2c98
#define CountObjectArtBlocks target_02031188
#define GetFreeObjectTileCount target_0203135c
#define CountArtBlocks target_02031200
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ShowButtonStateAndPlaySound target_02037bd4
#define StartMotionDelay target_0200f274
#define DrawPromptTextLayer target_02038ca0
#define MoveDisplayObjectTo target_0200f084
#define SetMotionReverse target_0200ee2c
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord gMakerCallbacks[], gNoCallback;
extern u8 *gSaveWriteRecord, gSaveManagerHigh[], target_021b5d24[], gMessageBank[], gBgLayers[];
extern int gMakerArtItem, gMakerObject;
int CountObjectArtBlocks(u8 *, int), GetFreeObjectTileCount(u8 *), CountArtBlocks(u8 *, int, int),
    GetMessageString(u8 *, int), HasExtendedRuleTime(u8 *);
void PlaySoundEffect(u8 *, int), ShowSelectionPromptMessage(u8 *, int, u8 *, int),
    ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    ShowButtonStateAndPlaySound(u8 *, int, int, int, int), StartMotionDelay(u8 *, int),
    DrawPromptTextLayer(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    MoveDisplayObjectTo(u8 *, int, int, int, int), SetMotionReverse(u8 *, int),
    RestoreMakerPanels(u8 *), FillTilemapRange(u8 *, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int);
}

extern "C" void StoreMakerGameLength(u8 *scene) {
    u8 **owner = &gSaveWriteRecord;
    u8 *save = (*owner);
    scene[88] &= ~128;
    u8 *details = save + 0xdb89;
    if (*(int *)(scene + 0x1e824) != 0 || !details[0xa7c] || !HasExtendedRuleTime(save))
        RestoreMakerPanels(scene);
    else {
        SetControlVisibility(scene + 0x182ec, 0);
        FillTilemapRange(gBgLayers, 0);
        SizePromptToText(scene, scene + 0x27e4, GetMessageString(gMessageBank, 0xa0006), 0x260, 0,
                         11, 12, 20);
        MemberCallbackRecord cb = gMakerCallbacks[118];
        cb.encodedThisAdjustment -= 112;
        ShowPromptSingleA(scene, cb, gNoCallback);
    }
    (*owner)[0xe605] = *(int *)(scene + 0x1e824);
}
