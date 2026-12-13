/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithGlobalField main_0202d360_usa_m2c
#define ClearBuffer100 main_0202d760_usa_m2c
#define CallWriteRuleBits main_0202d684_usa_m2c
#define WriteRuleBits target_0202d610
#define ValidateLoadedCreation target_0202d79c
#define MemFill32 target_02095568
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 WriteRuleBits();
 ValidateLoadedCreation();
 MemFill32();
extern M2C_UNK gSaveManagerHigh;

void CallWithGlobalField(void *arg0) {
    ValidateLoadedCreation(arg0, M2C_FIELD(&gSaveManagerHigh, s32 *, 0xB0C), 0);
}

void ClearBuffer100(void *arg0) {
    MemFill32(0, arg0, 0x100);
}

void CallWriteRuleBits(void) {
    WriteRuleBits();
}

