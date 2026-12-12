/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveRecordWithPrompt ov008_021ded40_usa_Function
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define CheckFileExistsWhenIdle target_0200604c
#define IsStorageFlag2Clear target_02039df4
#define StartScreenFadeOnce target_02005f30
#define gNoCallback target_020bfc00
#define IsValidArchiveHeader target_0202da58
#define LoadSaveRecordToBuffer target_0202be60
#define SetRecordSlotHalfword target_0202a3dc
#define gMessageBank target_021a2760
#define InitNameEntryScene target_021df038
#define GetSaveRecordTableEntry target_0202a41c
#define ClearBuffer100 target_0202d760
#define PlaySoundEffect target_02005ba4
#define LoadRecordSlotArchives target_021e3578
#define OpenCategoryRecordWhenReady target_021e0e6c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define CommitSaveWithWorkerSync target_0202c25c
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef MemberCallbackRecord CB;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_021a5d24[];
extern u8 gSaveManager[];
extern s32 target_021a2c34;
extern s32 target_021a2bec;
extern u8 target_020ca010[];
extern u8 gSaveManagerHigh[];
extern u8 gMessageBank[];
extern u8 target_021a2cd4[];
extern CB gNoCallback;
s32 IsValidArchiveHeader(u8 *);
void LoadSaveRecordToBuffer(u8 *, u8 *, s32, s32, s32);
void CheckFileExistsWhenIdle(u8 *, s32);
s32 IsStorageFlag2Clear(void);
void StartScreenFadeOnce(u8 *, s32);
void InitNameEntryScene(u8 *);
s32 GetSaveRecordTableEntry(u8 *, s32, s32);
void SetRecordSlotHalfword(u8 *, s32, s32, s32);
void ClearBuffer100(u8 *);
void PlaySoundEffect(u8 *, s32);
void LoadRecordSlotArchives(u8 *);
void OpenCategoryRecordWhenReady(u8 *);
u8 *GetMessageString(u8 *, s32);
void SizePromptToText(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
void ConfigurePromptWindow_02038514(u8 *, CB, CB);
void CommitSaveWithWorkerSync(u8 *);
}

extern "C" void SaveRecordWithPrompt(u8 *s)
{
    s32 i;
    u8 *mgr = target_021a5d24;
    if (IsValidArchiveHeader(mgr) == 0) {
        for (i = 0; i < 2; i++)
            LoadSaveRecordToBuffer(gSaveManager, s + 0x24c8 + (i << 16), target_021a2c34, 10, i);
    }
    switch (target_021a2c34) {
    case 0:
        CheckFileExistsWhenIdle(target_020ca010, 0x16);
        if (IsStorageFlag2Clear())
            StartScreenFadeOnce(target_020ca010, 0x161);
        break;
    case 1:
        CheckFileExistsWhenIdle(target_020ca010, 0x17);
        if (IsStorageFlag2Clear())
            StartScreenFadeOnce(target_020ca010, 0x162);
        break;
    case 2:
        CheckFileExistsWhenIdle(target_020ca010, 0x18);
        if (IsStorageFlag2Clear())
            StartScreenFadeOnce(target_020ca010, 0x163);
        break;
    }
    InitNameEntryScene(s);
    s32 flag = 0;
    if (IsValidArchiveHeader(mgr) != 0) {
        u8 *d = gSaveManager;
        switch (W(gSaveManagerHigh, 0xb10)) {
        case 0: {
            s32 r = GetSaveRecordTableEntry(d, target_021a2c34, W(d, 0x28b14));
            SetRecordSlotHalfword(d, target_021a2c34, target_021a2bec, r);
            break;
        }
        case 1:
            SetRecordSlotHalfword(d, target_021a2c34, target_021a2bec,
                            (u16)((W(d, 0x28b14) + 1) | 0xc000));
            break;
        }
        gSaveManagerHigh[0xb08] = 1;
        ClearBuffer100(mgr);
        for (i = 0; i < 2; i++)
            LoadSaveRecordToBuffer(gSaveManager, s + 0x24c8 + (i << 16), target_021a2c34, 10, i);
        PlaySoundEffect(s + 0x22654, 0x23);
        flag = 1;
    }
    LoadRecordSlotArchives(s);
    OpenCategoryRecordWhenReady(s);
    if (flag) {
        u8 *r = GetMessageString(gMessageBank, target_021a2c34 + 0x30002);
        SizePromptToText(s, s + 0x22618, r, 0x280, 1, 0xb, 0xc, 0x14);
        ConfigurePromptWindow_02038514(s, gNoCallback, gNoCallback);
        if (gSaveManagerHigh[0xb08] != 0)
            CommitSaveWithWorkerSync(gSaveManager);
    }
    target_021a2cd4[0x1c] = 0;
    W(target_021a2cd4, 0x18) = 0;
}
