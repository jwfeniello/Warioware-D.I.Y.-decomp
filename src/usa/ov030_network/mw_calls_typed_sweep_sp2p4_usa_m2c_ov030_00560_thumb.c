/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define atermset_GetFirstElement ov030_02226c20_usa_m2c_sweep_sp2p4_byte
#define atermset_GetElementData target_02226bd1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

 atermset_GetElementData();

void atermset_GetFirstElement(u16 *arg0, s32 *arg1, s32 *arg2) {
    u32 sp0;
    u16 temp_r2;
    u32 temp_r5;

    temp_r5 = ((void *)arg0) + 8;
    sp0 = temp_r5;
    temp_r2 = *arg0;
    atermset_GetElementData(&sp0, temp_r5 + (u16) ((u8) ((s32) temp_r2 >> 8) | (0xFF00 & (temp_r2 << 8))), arg1, arg2);
}

