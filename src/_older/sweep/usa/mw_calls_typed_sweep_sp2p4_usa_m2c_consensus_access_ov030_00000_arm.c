/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_GetMemPtr target_0220c9b8
#define MI_CpuFill8 target_0209561c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void * DWCi_AC_GetMemPtr();
void MI_CpuFill8();
void MemCopyAsm();
void target_0220c70c();

void ov030_0220c6a8_usa_m2c_consensus_access_sweep_sp2p4_calls(s32 arg0, void *arg1, u8 arg2, void *arg3, s32 arg4) {
    void *temp_r4;

    temp_r4 = DWCi_AC_GetMemPtr(1);
    if (arg3 != NULL) {
        MemCopyAsm(arg3, (u32) (temp_r4 + 0x18), 0xAU);
    } else {
        MI_CpuFill8((u32) (temp_r4 + 0x18), 0, 0xAU);
    }
    M2C_FIELD(temp_r4, s8 *, 0x22) = (s8) arg4;
    target_0220c70c(arg0, arg1, arg2);
}

