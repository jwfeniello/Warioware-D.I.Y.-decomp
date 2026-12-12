/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferDialogConfirm ov005_021f9440_usa_m2c_stackargs_objects_sweep_sp2p4_both_s
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferSlotEnabled target_0220185c
#define SetControlVisibility target_0200ea20
#define SaveTransferChanges target_021f8284
#define ShowTransferModeTilemap target_021fd338
#define CloseTransferDialog target_021ff514
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_02204fa0;
void SetControlVisibility();
void SaveTransferChanges();
void ShowTransferModePanelLayout();
void ShowTransferModeTilemap();
void CloseTransferDialog();
void SetTransferSlotEnabled();

void HandleTransferDialogConfirm(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    s32 outgoing_14;
    s32 outgoing_10;
    u8 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;

    if (arg3 == 0) {
        if (arg1 != 0) {
            M2C_FIELD(arg0, Copy2 *, 0x28d5c) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xa40);
            SetTransferSlotEnabled(arg0, 1, 1, 0);
            M2C_FIELD(arg0, Copy2 *, 0x28d64) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xb8);
            SetTransferSlotEnabled(arg0, 2, 1, 0);
            outgoing_0 = 0x70078;
            outgoing_4 = 0x70077;
            outgoing_8 = 0x70075;
            outgoing_c = 0;
            outgoing_10 = M2C_FIELD(&target_02204fa0, s32 *, 0x3D8);
            outgoing_14 = M2C_FIELD(&target_02204fa0, s32 *, 0x3DC);
            outgoing_18 = M2C_FIELD(&target_02204fa0, s32 *, 0xC0);
            outgoing_1c = M2C_FIELD(&target_02204fa0, s32 *, 0xC4);
            outgoing_20 = M2C_FIELD(&target_02204fa0, s32 *, 0x9F8);
            outgoing_24 = M2C_FIELD(&target_02204fa0, s32 *, 0x9FC);
            ShowTransferModeTilemap(arg0, 0x70016, 0x700A4, 0x70071, outgoing_0, outgoing_4, outgoing_8, outgoing_c, M2C_FIELD(&target_02204fa0, const Copy2 *, 0x3d8), M2C_FIELD(&target_02204fa0, const Copy2 *, 0xc0), M2C_FIELD(&target_02204fa0, const Copy2 *, 0x9f8));
            if (arg2 != 0) {
                ShowTransferModePanelLayout(arg0, 4U);
                SaveTransferChanges(arg0);
            }
        } else if (arg2 == 0) {
            ShowTransferModePanelLayout(arg0, 7U);
            if (*M2C_FIELD(arg0, u8 **, 0x28E7C) != 0) {
                CloseTransferDialog(arg0, 0);
            }
        }
        SetControlVisibility(arg0 + 0x93D4, arg1);
    }
}

