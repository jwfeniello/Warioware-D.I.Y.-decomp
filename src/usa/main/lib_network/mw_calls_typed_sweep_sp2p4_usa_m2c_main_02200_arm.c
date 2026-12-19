/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsCoreIsShutdown main_020519b0_usa_m2c_sweep_sp2p4_natural
#define gsiLargeIntDiv target_020521ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 gsiLargeIntDiv();
extern s32 target_02051608();

s32 gsCoreIsShutdown(void) {
    M2C_UNK *temp_r0;

    temp_r0 = target_02051608();
    if (M2C_FIELD(temp_r0, s32 *, 0xC) != 0) {
        return 1;
    }
    if (M2C_FIELD(temp_r0, s32 *, 0) == 0) {
        return 2;
    }
    return 0;
}

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_1200_1_arm.c. */
void main_0205218c_usa_m2c_sweep_sp2p4_byte(u32 *arg0, u32 *arg1, void *arg2, void *arg3) {
    gsiLargeIntDiv(((void *)arg0) + 4, *arg0, arg1, arg2, arg3);
}

