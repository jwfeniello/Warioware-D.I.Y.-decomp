/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveMenuEntryCursor ov002_021e2250_usa_m2c_sweep_sp2p4_byte
#define MoveControlToControl target_0200ef78
#define MoveSpriteToObjectPos target_0200f144
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
#define UpdateMenuEntryTabsAndPreview target_021e832c
#define DrawMenuEntryDetails target_021e8550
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 MoveControlToControl();
 MoveSpriteToObjectPos();
 PlayEntrySoundEffect_021e66b0();
 UpdateMenuEntryTabsAndPreview();
 DrawMenuEntryDetails();
extern s32 target_021a2cc0;
extern s32 target_021a2cc4;

void MoveMenuEntryCursor(void *arg0, void *arg1) {
    if (target_021a2cc0 == M2C_FIELD(arg1, u8 *, 0xBC)) {
        return;
    }
    PlayEntrySoundEffect_021e66b0(arg0, arg1, 0);
    target_021a2cc0 = (s32) M2C_FIELD(arg1, u8 *, 0xBC);
    target_021a2cc4 = 0;
    MoveSpriteToObjectPos(((void *)arg0) + 0x7684, arg1, 8, 4);
    MoveControlToControl(((void *)arg0) + 0xADFC, (target_021a2cc4 * 0x170) + (s32) (((void *)arg0) + 0x913C));
    UpdateMenuEntryTabsAndPreview(arg0, 0);
    DrawMenuEntryDetails(arg0);
}

