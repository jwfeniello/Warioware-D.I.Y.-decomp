/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_AC_GetMemPtr target_0220c9b8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

extern void * DWCi_AC_GetMemPtr(u32);

void ov030_0220e088_usa_linear_expressions(u32 arg0) {
    void * result0;
    result0 = DWCi_AC_GetMemPtr(0x10u);
    *(u16 *)((((u32)result0) + 0xd16)) = ((*(u16 *)((((u32)result0) + 0xd16))) | (1 << ((((u32)(arg0) > (u32)(0xdu)) ? 0xdu : arg0) - 0x1)));
    return;
}

