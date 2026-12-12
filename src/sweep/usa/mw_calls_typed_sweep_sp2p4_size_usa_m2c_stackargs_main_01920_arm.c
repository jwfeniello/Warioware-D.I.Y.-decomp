/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MovePanelObjectByOffset main_0204585c_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define MovePanelObjectAndGuide target_020458c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 MovePanelObjectAndGuide(void *, void *, s16, s16, u16, u8);

void MovePanelObjectByOffset(void *arg0, void *arg1, void *arg2, s32 arg3, s16 arg4) {
    u8 outgoing_4;
    u16 outgoing_0;
    s32 temp_lr;

    if ((arg1 != NULL) && (arg2 != NULL)) {
        temp_lr = M2C_FIELD(arg2, s32 *, 0xC);
        M2C_FIELD(arg0, s32 *, 0x13E8) = (s32) (u8) temp_lr;
        outgoing_0 = (s32) (u8) temp_lr;
        outgoing_4 = 1;
        MovePanelObjectAndGuide(arg0, arg1, (s16) (arg3 + (s16) M2C_FIELD(arg2, s32 *, 4)), (s16) (arg4 + (s16) M2C_FIELD(arg2, s32 *, 8)), outgoing_0, outgoing_4);
    }
}

