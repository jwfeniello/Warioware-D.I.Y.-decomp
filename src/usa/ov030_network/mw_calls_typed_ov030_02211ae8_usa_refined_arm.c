/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_Http_Add_HeaderItem ov030_02211ae8_usa_refined
#define Strlen_020ab40c target_020ab40c
#define DWC_Http_Add_HeaderItem_data_0224f5d4 target_0224f5d4
#define MemMove target_020a8c64
#define OS_SNPrintf target_02092cfc
#define DWCi_Http_ReallocBuffer target_02211dfc
#define strstr target_020ab7b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK MemMove();
extern s8 target_0224f4fc;
extern s8 DWC_Http_Add_HeaderItem_data_0224f5d4;
s32 OS_SNPrintf();
s32 DWCi_Http_ReallocBuffer();
s8 * strstr();
u32 Strlen_020ab40c();

s32 DWC_Http_Add_HeaderItem(s8 *arg0, s8 *arg1, s8 *arg2) {
    s32 temp_r1;
    s32 temp_r4_2;
    s8 *temp_r0;
    s8 temp_r8;
    s8 *temp_r9_2;
    u32 temp_r4;
    u32 temp_r9;
    void *temp_r5;

    temp_r5 = ((void *)arg0) + 0x19F8;
    temp_r4 = Strlen_020ab40c(arg2);
    temp_r9 = Strlen_020ab40c(&DWC_Http_Add_HeaderItem_data_0224f5d4);
    temp_r4_2 = temp_r4 + ((temp_r9 - 4) + Strlen_020ab40c(arg1));
    temp_r1 = M2C_FIELD(temp_r5, s32 *, 8) - M2C_FIELD(temp_r5, s32 *, 4);
    if (((s32) (temp_r4_2 + 1) > temp_r1) && (DWCi_Http_ReallocBuffer(arg0, temp_r5, (temp_r4_2 - temp_r1) + 1) == 0)) {
        return 1;
    }
    temp_r0 = strstr(M2C_FIELD(arg0, s8 **, 0x19F8), &target_0224f4fc);
    temp_r9_2 = ((void *)temp_r0) + 2;
    temp_r8 = M2C_FIELD(temp_r0, s8 *, 2);
    MemMove(&temp_r9_2[temp_r4_2], temp_r9_2, Strlen_020ab40c(temp_r9_2) + 1);
    temp_r9_2[OS_SNPrintf(temp_r9_2, temp_r4_2 + 1, &DWC_Http_Add_HeaderItem_data_0224f5d4, (u32) arg1, arg2)] = temp_r8;
    M2C_FIELD(temp_r5, s32 *, 4) = (s32) (M2C_FIELD(temp_r5, s32 *, 4) + temp_r4_2);
    return 0;
}

