/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFrameCopyPrompt ov017_021fda78_usa_m2c_sweep_sp2p4_byte
#define ShowFrameResizePromptMsg0D ov017_021fdac4_usa_m2c_sweep_sp2p4_byte
#define ShowFrameResizePromptMsg11 ov017_021fdb10_usa_m2c_sweep_sp2p4_byte
#define ShowAnimationSourcePrompt ov017_021fdb5c_usa_m2c_sweep_sp2p4_byte
#define ShowAnimationCopyDestPrompt ov017_021fdba8_usa_m2c_sweep_sp2p4_byte
#define ShowFramePromptText_021fdbf4 ov017_021fdbf4_usa_m2c_sweep_sp2p4_byte
#define ShowFramePromptText_021fdc40 ov017_021fdc40_usa_m2c_sweep_sp2p4_byte
#define DrawPromptText target_02038bbc
#define ClearTopScreenTilemap target_02038c68
#define GetMessageString target_0200c3cc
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
 DrawPromptText();
 ClearTopScreenTilemap();
M2C_UNK * GetMessageString();
extern M2C_UNK target_021a2760;

void ShowFrameCopyPrompt(void *arg0) {
    DrawPromptText(arg0, ((void *)arg0) + 0x24D8, GetMessageString(&target_021a2760, 0x10000A));
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
}

void ShowFrameResizePromptMsg0D(void *arg0) {
    DrawPromptText(arg0, ((void *)arg0) + 0x24D8, GetMessageString(&target_021a2760, 0x10000D));
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
}

void ShowFrameResizePromptMsg11(void *arg0) {
    DrawPromptText(arg0, ((void *)arg0) + 0x24D8, GetMessageString(&target_021a2760, 0x100011));
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
}

void ShowAnimationSourcePrompt(void *arg0) {
    DrawPromptText(arg0, ((void *)arg0) + 0x24D8, GetMessageString(&target_021a2760, 0x10000B));
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
}

void ShowAnimationCopyDestPrompt(void *arg0) {
    DrawPromptText(arg0, ((void *)arg0) + 0x24D8, GetMessageString(&target_021a2760, 0x10000C));
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
}

void ShowFramePromptText_021fdbf4(void *arg0) {
    DrawPromptText(arg0, ((void *)arg0) + 0x24D8, GetMessageString(&target_021a2760, 0x100010));
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
}

void ShowFramePromptText_021fdc40(void *arg0, s32 arg1) {
    s32 var_r1;

    if (arg1 != 0) {
        var_r1 = 0x10000E;
    } else {
        var_r1 = 0x10000F;
    }
    DrawPromptText(arg0, ((void *)arg0) + 0x24D8, GetMessageString(&target_021a2760, var_r1));
    M2C_FIELD(arg0, u8 *, 0xCB0) = (u8) ((M2C_FIELD(arg0, u8 *, 0xCB0) & ~1) | 1);
    ClearTopScreenTilemap(arg0);
}

