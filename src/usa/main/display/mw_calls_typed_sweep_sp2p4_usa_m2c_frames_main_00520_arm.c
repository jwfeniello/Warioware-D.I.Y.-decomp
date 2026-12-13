/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveAllDisplayChildren main_02011360_usa_m2c_sweep_sp2p4_frame_c
#define CopyWidgetVector target_020113c4
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define ClearPointerVector target_0201139c
#define SwapPointerVectors target_0201147c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK * CopyWidgetVector();
M2C_UNK DestroyVectorStorage_02001dd4();
void ClearPointerVector();
void SwapPointerVectors();

void RemoveAllDisplayChildren(s32 arg0) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[8];
    } frame;

    ClearPointerVector(arg0 + 0xC8);
    CopyWidgetVector(&frame.sp0, arg0 + 0xC8);
    SwapPointerVectors(&frame.sp0, arg0 + 0xC8);
    DestroyVectorStorage_02001dd4(&frame.sp0);
}

