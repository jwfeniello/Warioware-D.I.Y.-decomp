/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTransferEntryData ov005_021fa554_usa_context
#define CopyGraphicsDataToVram target_02008f1c
#define MemFill32_0209561c target_0209561c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 CopyGraphicsDataToVram();
 MemFill32_0209561c();
extern M2C_UNK target_021a0ad0;

void CopyTransferEntryData(s32 arg0, void *arg1, s32 arg2) {
    s32 temp_r4;
    u16 temp_r1;
    u16 temp_r2;

    temp_r4 = ((s32) arg1 * 0x14) + (s32) &target_021a0ad0;
    CopyGraphicsDataToVram((void *) temp_r4, 0, M2C_FIELD(arg2, void **, 4), 0, (u32) M2C_FIELD(arg2, u16 *, 8));
    temp_r2 = M2C_FIELD(temp_r4, u16 *, 8);
    temp_r1 = M2C_FIELD(arg2, u16 *, 8);
    if ((u32) temp_r2 <= (u32) temp_r1) {
        return;
    }
    MemFill32_0209561c(M2C_FIELD(temp_r4, s32 *, 4) + temp_r1, 0, temp_r2 - temp_r1);
}

