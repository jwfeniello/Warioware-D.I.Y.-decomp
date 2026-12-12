/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideTransferPromptWidgets ov005_021fba44_usa_context
#define ApplyTouchScrollOffset ov005_021fbc68_usa_context
#define ClampInt_021f384c target_021f384c
#define IsTransferStateActive target_021fbc44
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


 ClampInt_021f384c();
extern s32 target_020c94f4;
extern s32 IsTransferStateActive();

void HideTransferPromptWidgets(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x6CF0) = (u8) (M2C_FIELD(arg0, u8 *, 0x6CF0) & ~1);
    M2C_FIELD(arg0, u8 *, 0x6DC8) = (u8) (M2C_FIELD(arg0, u8 *, 0x6DC8) & ~1);
    if (IsTransferStateActive(arg0) == 0) {
        M2C_FIELD(arg0, u8 *, 0x6C18) = (u8) (M2C_FIELD(arg0, u8 *, 0x6C18) & ~1);
    }
}

s32 * ApplyTouchScrollOffset(void *arg0, s32 arg1) {
    s32 sp4;
    s32 sp0;
    u32 var_r0;

    var_r0 = (u32) (M2C_FIELD(arg1, u8 *, 0x20) << 0x1C) >> 0x1F;
    if (var_r0 != 0) {
        sp4 = 0 - M2C_FIELD(arg1, s16 *, 0x38);
        sp0 = 0 - M2C_FIELD(arg1, s16 *, 0x3A);
        ClampInt_021f384c(&sp0, -0xC0, 0xC0);
        ClampInt_021f384c(&sp4, -0xFF, 0xFF);
        var_r0 = (u32) &target_020c94f4;
        M2C_FIELD((u32) &target_020c94f4, s32 *, 0x1F4) = sp4;
        M2C_FIELD((u32) &target_020c94f4, s32 *, 0x1F8) = sp0;
    }
    return (s32 *) var_r0;
}

