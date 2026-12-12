/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithGlobalField main_0202d360_usa_m2c
#define ClearBuffer100 main_0202d760_usa_m2c
#define CallWriteRuleBits main_0202d684_usa_m2c
#define WriteRuleBits target_0202d610
#define LoadAndValidateSaveRecord target_0202d79c
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 WriteRuleBits();
 LoadAndValidateSaveRecord();
 MemFill32();
extern M2C_UNK target_021cad24;

void CallWithGlobalField(void *arg0) {
    LoadAndValidateSaveRecord(arg0, M2C_FIELD(&target_021cad24, s32 *, 0xB0C), 0);
}

void ClearBuffer100(void *arg0) {
    MemFill32(0, arg0, 0x100);
}

void CallWriteRuleBits(void) {
    WriteRuleBits();
}

