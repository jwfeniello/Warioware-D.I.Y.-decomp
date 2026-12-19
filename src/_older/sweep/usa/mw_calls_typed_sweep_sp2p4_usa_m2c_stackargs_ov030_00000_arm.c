/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_AC_SetSpecifyApEx ov030_0220c6a8_usa_m2c_stackargs_sweep_sp2p4_byte
#define DWCi_AC_Free ov030_0220c830_usa_m2c_stackargs_sweep_sp2p4_natural
#define DWCi_AC_FreeAll ov030_0220c894_usa_m2c_stackargs_sweep_sp2p4_natural
#define DWCi_AC_GetPhase ov030_0220ca70_usa_m2c_stackargs_sweep_sp2p4_natural
#define DWCi_AC_GetMemPtr target_0220c9b8
#define gAcBlocks target_02252720
#define MI_CpuFill8 target_0209561c
#define MI_CpuCopy8 target_020956d8
#define DWC_AC_SetSpecifyAp target_0220c70c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern M2C_UNK gAcBlocks;
void * DWCi_AC_GetMemPtr(s32);
void MI_CpuFill8(u32, s32, u32);
void MI_CpuCopy8(void *, u32, u32);
void DWC_AC_SetSpecifyAp(s32, void *, u8);

void DWC_AC_SetSpecifyApEx(s32 arg0, void *arg1, u8 arg2, void *arg3, s32 arg4) {
    void *temp_r4;

    temp_r4 = DWCi_AC_GetMemPtr(1);
    if (arg3 != NULL) {
        MI_CpuCopy8(arg3, (u32) (((void *)temp_r4) + 0x18), 0xAU);
    } else {
        MI_CpuFill8((u32) (((void *)temp_r4) + 0x18), 0, 0xAU);
    }
    M2C_FIELD(temp_r4, s8 *, 0x22) = (s8) arg4;
    DWC_AC_SetSpecifyAp(arg0, arg1, arg2);
}

void DWCi_AC_Free(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_r2;
    void *temp_r0;

    temp_r0 = DWCi_AC_GetMemPtr(1);
    if (temp_r0 == NULL) {
        return;
    }
    temp_r2 = M2C_FIELD(temp_r0, u8 *, 8);
    if (!(temp_r2 & arg0)) {
        return;
    }
    M2C_FIELD(temp_r0, u8 *, 8) = (u8) (temp_r2 & ~arg0);
    M2C_FIELD(temp_r0, M2C_UNK (**)(s32, s32, s32), 4)(arg0, arg1, arg2);
    if (arg0 == 1) {
        M2C_FIELD(&gAcBlocks, s32 *, 0xC) = 0;
    }
}

void DWCi_AC_FreeAll(void) {
    u8 temp_r0_2;
    void *temp_r0;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r1_3;
    void *temp_r1_4;

    temp_r0 = DWCi_AC_GetMemPtr(1);
    if (temp_r0 == NULL) {
        return;
    }
    if (M2C_FIELD(temp_r0, u8 *, 8) & 0x10) {
        temp_r1 = DWCi_AC_GetMemPtr(0x10);
        M2C_FIELD(temp_r0, u8 *, 8) = (u8) (M2C_FIELD(temp_r0, u8 *, 8) & ~0x10);
        M2C_FIELD(temp_r0, M2C_UNK (**)(M2C_UNK, void *, s32), 4)(0x10, temp_r1, 0xD18);
    }
    if (M2C_FIELD(temp_r0, u8 *, 8) & 8) {
        temp_r1_2 = DWCi_AC_GetMemPtr(8);
        M2C_FIELD(temp_r0, u8 *, 8) = (u8) (M2C_FIELD(temp_r0, u8 *, 8) & ~8);
        M2C_FIELD(temp_r0, M2C_UNK (**)(M2C_UNK, void *, s32), 4)(8, temp_r1_2, 0xC);
    }
    if (M2C_FIELD(temp_r0, u8 *, 8) & 4) {
        temp_r1_3 = DWCi_AC_GetMemPtr(4);
        M2C_FIELD(temp_r0, u8 *, 8) = (u8) (M2C_FIELD(temp_r0, u8 *, 8) & ~4);
        M2C_FIELD(temp_r0, M2C_UNK (**)(M2C_UNK, void *, s32), 4)(4, temp_r1_3, 0x58);
    }
    if (M2C_FIELD(temp_r0, u8 *, 8) & 2) {
        temp_r1_4 = DWCi_AC_GetMemPtr(2);
        M2C_FIELD(temp_r0, u8 *, 8) = (u8) (M2C_FIELD(temp_r0, u8 *, 8) & ~2);
        M2C_FIELD(temp_r0, M2C_UNK (**)(M2C_UNK, void *, s32), 4)(2, temp_r1_4, 0x2300);
    }
    temp_r0_2 = M2C_FIELD(temp_r0, u8 *, 8);
    if (!(temp_r0_2 & 1)) {
        return;
    }
    M2C_FIELD(temp_r0, u8 *, 8) = (u8) (temp_r0_2 & ~1);
    M2C_FIELD(temp_r0, M2C_UNK (**)(M2C_UNK, void *, s32), 4)(1, temp_r0, 0x24);
    M2C_FIELD(&gAcBlocks, s32 *, 0xC) = 0;
}

u32 DWCi_AC_GetPhase(void) {
    if (M2C_FIELD(&gAcBlocks, void **, 0xC) != NULL) {
        return (u32) M2C_FIELD(M2C_FIELD(&gAcBlocks, void **, 0xC), u8 *, 9);
    }
    return 0U;
}

