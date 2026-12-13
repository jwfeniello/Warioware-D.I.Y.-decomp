/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallDestructorCallback main_020b5e5c_usa_m2c_stackargs_sweep_sp2p4_natural
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void CallDestructorCallback(void *arg0) {
    M2C_UNK (*temp_r2)(s32, M2C_UNK);
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_r1 != 0) {
        temp_r2 = M2C_FIELD(arg0, M2C_UNK (**)(s32, M2C_UNK), 8);
        if (temp_r2 != NULL) {
            temp_r2(temp_r1, -1);
        }
    }
}

