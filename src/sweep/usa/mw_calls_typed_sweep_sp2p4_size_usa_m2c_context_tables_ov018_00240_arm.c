/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetArrangementBarX ov018_021f44b0_usa_m2c_context_tables_sweep_sp2p4_array0_s
#define IsArrangementMode5 target_021f7928
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK target_0220b5e0;
extern s32 IsArrangementMode5();

s16 GetArrangementBarX(s32 arg0, s32 arg1) {
    s16 var_r0;
    s32 temp_r1;

    if (IsArrangementMode5((void *) arg0) != 0) {
        temp_r1 = arg1 + 0x19;
        if (arg1 < 0xC) {
            var_r0 = *(s16 *)((u8 *)&target_0220b5e0 + ((temp_r1 << 6))) + 8;
        } else {
            var_r0 = *(s16 *)((u8 *)&target_0220b5e0 + ((temp_r1 << 6))) + 0x10;
        }
        return var_r0;
    }
    return *(s16 *)((u8 *)&target_0220b5e0 + (((arg1 + 0x19) << 6)));
}

