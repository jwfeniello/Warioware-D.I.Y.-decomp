/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RebuildWidgetList main_02011360_usa_m2c_sweep_sp2p4_frame_c
#define CopyWidgetVector target_020113c4
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define UpdateTimerDelta target_0201139c
#define SwapListNodes target_0201147c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

M2C_UNK * CopyWidgetVector();
M2C_UNK DestroyVectorStorage_02001dd4();
void UpdateTimerDelta();
void SwapListNodes();

void RebuildWidgetList(s32 arg0) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[8];
    } frame;

    UpdateTimerDelta(arg0 + 0xC8);
    CopyWidgetVector(&frame.sp0, arg0 + 0xC8);
    SwapListNodes(&frame.sp0, arg0 + 0xC8);
    DestroyVectorStorage_02001dd4(&frame.sp0);
}

