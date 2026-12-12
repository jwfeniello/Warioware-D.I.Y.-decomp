/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopySoundRecord main_02031e70_usa_m2c
#define CallClearAndInitTrackData main_02031fa4_usa_m2c
#define ClearBuffer3800_020320d0 main_020320d0_usa_m2c
#define ClearBuffer3800_02032160 main_02032160_usa_m2c
#define MemFill32 target_02095568
#define CopySoundRecordData target_02031da4
#define ClearAndInitTrackData target_02031ebc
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


 CopySoundRecordData();
 ClearAndInitTrackData();
 MemFill32();

void CopySoundRecord(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    CopySoundRecordData((u8 *) ((arg3 * 0x114) + (arg0 + 7)), (u8 *) ((arg2 * 0x114) + (arg1 + 7)));
}

void CallClearAndInitTrackData(void) {
    ClearAndInitTrackData();
}

void ClearBuffer3800_020320d0(void *arg0) {
    MemFill32(0, arg0, 0x3800);
}

void ClearBuffer3800_02032160(void *arg0) {
    MemFill32(0, arg0, 0x3800);
}

