/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiCanFreeProfile main_02067394_usa_m2c_stackargs_sweep_sp2p4_natural
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 gpiCanFreeProfile(void *arg0) {
    if ((arg0 != NULL) && (M2C_FIELD(arg0, s32 *, 0x10) == 0) && (M2C_FIELD(arg0, s32 *, 8) == 0) && (M2C_FIELD(arg0, s32 *, 0xC) == 0) && (M2C_FIELD(arg0, s32 *, 0x1C) == 0) && (M2C_FIELD(arg0, s32 *, 0x14) == 0)) {
        return 1;
    }
    return 0;
}

