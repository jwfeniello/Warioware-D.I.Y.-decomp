/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferMenuPrompt target_021fcb2c
#define ClearTransferPromptIfIdle target_021fc6c4
#define RouteTransferPrompt target_02200620
#define gSaveRecord2000 target_021a4d24
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define RestoreTransferState target_021e6ec4
#define WriteSaveAndWait target_0202c25c
#define GetTransferRecordInPair target_021ed528
#define GetTransferBuffer_0220298c target_0220298c
#define MemCopyAsm target_020956d8
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
#define GetCappedSceneCounter target_021f08d0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ShowPromptSingleA target_02038514
#define gNoCallback target_020bfc00
/* NAMES END */
#include "generated/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[], target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ShowPromptPlain(u8 *, u8 *, MemberCallbackRecord), PlaySoundEffect(u8 *, int),
    RequestTransferChannelItem(u8 *, u8), QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern u8 *target_021a2b90;
extern MemberCallbackRecord target_02205af0, target_02205ad8;
int ClearTransferPromptIfIdle(u8 *),
    RouteTransferPrompt(u8 *, MemberCallbackRecord, MemberCallbackRecord);
void ConfigureTransferTransition(u8 *, MemberCallbackRecord, int, int, int),
    SetTransferPromptCallback(u8 *, int, MemberCallbackRecord);
}
extern "C" {
extern MemberCallbackRecord target_02205660;
extern unsigned target_021a59ec;
extern u8 gSaveRecord2000[], gSaveManagerHigh[], gSaveManager[];
void RestoreTransferState(u8 *), WriteSaveAndWait(u8 *);
int GetCappedSceneCounter(u8 *);
}
extern "C" {
extern MemberCallbackRecord target_022062c0;
extern int target_021a2b80, target_021a2bd0;
extern u8 *target_021a2bb8;
u8 *GetTransferRecordInPair(u8 *, int, int), *GetTransferBuffer_0220298c(u8 *, int, int);
void MemCopyAsm(u8 *, u8 *, int);
}

extern "C" void ov005_021ef43c_usa_CopySelectedMenuRecord_v14(u8 *s) {
    if (ClearTransferPromptIfIdle(s) ||
        RouteTransferPrompt(s, target_022062c0, target_02205fa0[99]))
        return;
    RestoreTransferState(s);
    u8 *entry = GetTransferRecordInPair(s, target_021a2b80, target_021a2bd0);
    *(int *)(entry + 24) = 0;
    *(int *)(entry + 8) = 1;
    u8 *dest = GetTransferBuffer_0220298c(s, target_021a2b80, 0);
    MemCopyAsm(dest, target_021a2b80 * 512 + target_021a2bb8 + target_021a2bd0 * 256, 256);
    ShowTransferMenuPrompt(s, GetMessageString(gMessageBank, 0x7004b), s + 0x28610, s + 0x28b4c);
    MemberCallbackRecord cb = target_02204fa0[265];
    cb.encodedThisAdjustment -= 112;
    ShowPromptSingleA(s, cb, gNoCallback);
    u8 *flags = gSaveRecord2000;
    if (!flags[0xc99]) {
        flags[0xc99] = 1;
        gSaveManagerHigh[0xb08] = 1;
        WriteSaveAndWait(gSaveManager);
    }
}
