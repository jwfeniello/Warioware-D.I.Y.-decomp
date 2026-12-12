/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleNameEntrySaveAction ov008_021e10b8_usa_Function
#define gSaveManager target_021a2d24
#define gBackupDevice target_0219f920
#define ActivateButtonAndPlaySound target_02037bd4
#define FreeSaveDataBuffer target_0202b2c0
#define CallIfEnabled target_020075e0
#define SetAnimationActive target_0200ee2c
#define ShowControlWithParams target_02012198
#define MemCopyAsm target_020956d8
#define AllocAndLoadSceneBuffer target_0202b26c
#define gEditLock target_021a2c24
#define gMessageBank target_021a2760
#define CopyFromSaveSubBuffer target_0202b244
#define IsValidArchiveHeader target_0202da58
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define InitMicrogameArchive target_0202e96c
#define InitBlankRecord target_02031ebc
#define InitBlankRecordType1 target_02031f18
#define ClearBuffer3800_020320d0 target_020320d0
#define InitBlankRecordType2 target_020320e8
#define RestartControlAnimation target_0200f274
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define GetMessageString target_0200c3cc
#define SetModeIfChanged target_020176c4
/* NAMES END */
#pragma always_inline on
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))

extern "C" {
extern s32 target_021a2bec;
extern s32 target_021a2c34;
extern s32 target_021cb854[];
extern u8 gSaveManager[];
struct BB { u8 x[0x100]; };
extern BB target_021b5d24;
extern u8 target_021e5540[];
extern u8 *target_021cb850;
extern u8 target_021a2d4c[];
extern u8 target_021a2d5f[];
extern s32 gEditLock;
extern u8 gBackupDevice[];
extern u8 target_021b5e14[];
extern s32 target_021a2bf0;
extern u8 gMessageBank[];
extern u8 target_021c3d24[];
void CopyFromSaveSubBuffer(u8 *, u8 *, s32);
s32 IsValidArchiveHeader(u8 *);
void ActivateButtonAndPlaySound(u8 *, u8 *, s32, s32, s32);
void ShowControlWithParams(u8 *, s32, s32, s32, s32);
void MemCopyAsm(u8 *, u8 *, s32);
void FreeSaveDataBuffer(u8 *);
void AllocAndLoadSceneBuffer(u8 *, u8 *, s32);
void ClearAndInitRecord_0202e7c0(u8 *);
void InitMicrogameArchive(u8 *, u8 *, u16, s32);
void InitBlankRecord(u8 *);
void InitBlankRecordType1(u8 *, u8 *, u16, s32);
void ClearBuffer3800_020320d0(u8 *);
void InitBlankRecordType2(u8 *, u8 *, u16, s32);
void CallIfEnabled(u8 *, u8 *);
void RestartControlAnimation(u8 *, s32);
void SetAnimationActive(u8 *, s32);
void SetControlVisibility(u8 *, s32);
void CloseControlIfOpen(u8 *);
u8 *GetMessageString(u8 *, s32);
void SetModeIfChanged(u8 *, u8 *);
}

struct Pos { s32 x, y; };
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; };
#define SETPOS(dst, src)                                       \
    do {                                                       \
        Pos p = *(Pos *)(target_021e5540 + (src));             \
        p.y -= 0x70;                                           \
        *(Pos *)(s + (dst)) = p;                               \
    } while (0)
#define SETCB(src) SETPOS(0x2faf8, src)

static inline void Load0(u8 *b, u8 *d)
{
    ClearAndInitRecord_0202e7c0(b);
    InitMicrogameArchive(b, d + 0x56, UH(d, 0x54), W(d, 0x50));
}
static inline void Load1(u8 *b, u8 *d)
{
    InitBlankRecord(b);
    InitBlankRecordType1(b, d + 0x56, UH(d, 0x54), W(d, 0x50));
}
static inline void Load2(u8 *b, u8 *d)
{
    ClearBuffer3800_020320d0(b);
    InitBlankRecordType2(b, d + 0x56, UH(d, 0x54), W(d, 0x50));
}

extern "C" void HandleNameEntrySaveAction(u8 *s, u8 *w)
{
    if (!((Bits *)(s + 0x2595c))->b3) {
        target_021cb854[target_021a2c34] = target_021a2bec;
        CopyFromSaveSubBuffer(gSaveManager, s + 0x24c8 + (target_021a2bec << 16), target_021a2c34);
        if (IsValidArchiveHeader(s + 0x24c8 + (target_021a2bec << 16)) != 0) {
            ActivateButtonAndPlaySound(s, w, 0, 1, 0);
            ShowControlWithParams(s + 0x2fa44, 2, 0x10, 1, 1);
            u8 *b = (u8 *)&target_021b5d24;
            b[0xa5] = 0;
            H(b, 0xd8) = 0;
            switch (target_021a2c34) {
            case 0: SETCB(0x70); break;
            case 1: SETCB(0x140); break;
            case 2: SETCB(0x50); break;
            }
            u8 *volatile *gp = &target_021cb850;
            u8 *cb = *gp;
            cb[0x47] = 0;
            MemCopyAsm(target_021a2d4c, cb + 0x35, 0x13);
            cb = *gp;
            cb[0x5a] = 0;
            MemCopyAsm(target_021a2d5f, cb + 0x48, 0x13);
            FreeSaveDataBuffer(gSaveManager);
            AllocAndLoadSceneBuffer(gSaveManager, b, target_021a2c34);
            gEditLock = 0;
            return;
        }
        ActivateButtonAndPlaySound(s, w, 0, 1, 0);
        FreeSaveDataBuffer(gSaveManager);
        u8 *d = gSaveManager;
        u8 *b;
        switch (target_021a2c34) {
        case 0:
            b = (u8 *)&target_021b5d24;
            Load0(b, d);
            CallIfEnabled(gBackupDevice, target_021b5e14);
            break;
        case 1:
            b = (u8 *)&target_021b5d24;
            Load1(b, d);
            CallIfEnabled(gBackupDevice, target_021b5e14);
            break;
        case 2:
            b = (u8 *)&target_021b5d24;
            Load2(b, d);
            CallIfEnabled(gBackupDevice, target_021b5e14);
            break;
        }
        s[0x58] |= 0x80;
        RestartControlAnimation(s + 0x38, 8);
        SETPOS(0xec, 0xa0);
        s[0xcb0] &= ~1;
        target_021a2bf0 = 7;
        SetAnimationActive(s + 0x237ec, 0);
        SetControlVisibility(s + 0x23acc, 1);
        CloseControlIfOpen(s + 0x23acc);
        SetAnimationActive(s + 0x23acc, 1);
        SetAnimationActive(s + 0x2464c, 0);
        s[0x24228] &= ~1;
        u8 *r = GetMessageString(gMessageBank, target_021a2c34 + 0x40000);
        SetModeIfChanged(s + 0x22e4, r);
        FreeSaveDataBuffer(gSaveManager);
        AllocAndLoadSceneBuffer(gSaveManager, (u8 *)&target_021b5d24, target_021a2c34);
    } else {
        s[0x58] |= 0x80;
        target_021c3d24[0x605] = (u8)W(s, 0x2fb20);
        ActivateButtonAndPlaySound(s, w, 0, 1, 0);
        ShowControlWithParams(s + 0x2fa44, 2, 0x10, 1, 1);
        SETCB(0x158);
    }
}
