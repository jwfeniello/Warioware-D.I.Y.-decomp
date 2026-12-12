/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteStateTransitionIfReady main_020244dc_usa_lines
#define PollStateFlags target_0202359c
#define QueueStateTransition target_02023130
#define IsConnectionReady target_020250c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 PollStateFlags();
s32 QueueStateTransition();
s32 IsConnectionReady();

void CompleteStateTransitionIfReady(u8 *arg0) {
    s32 temp_r0;
    s32 var_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0xF84);
    if (!((temp_r0 != 2) && (temp_r0 != 4))) {
        var_r0 = 4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 4) {
        return;
    }
    if (IsConnectionReady(arg0) == 0) {
        return;
    }
    PollStateFlags(arg0, 1, 0);
    QueueStateTransition(arg0, 1);
    M2C_FIELD(arg0, s8 *, 0xF6C) = 0;
    M2C_FIELD(arg0, s8 *, 0xF6D) = 0;
}

