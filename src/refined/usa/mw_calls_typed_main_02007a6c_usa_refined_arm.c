/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPaletteFile_02007a6c main_02007a6c_usa_refined
#define FreeHeapLocked target_0200274c
#define FindBlockPLTTAndInit target_02088554
#define AllocDynamicBuffer target_02007994
#define LoadPaletteData target_02007a08
#define LoadFile target_02001304
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK FreeHeapLocked();
M2C_UNK FindBlockPLTTAndInit();
extern s32 AllocDynamicBuffer();
extern s32 LoadPaletteData();
s32 LoadFile();

u32 LoadPaletteFile_02007a6c(void *arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, int arg4) {
    void *sp4;
    s32 temp_r0;
    u32 temp_r0_2;
    u32 var_r5;

    sp4 = NULL;
    var_r5 = arg4;
    temp_r0 = LoadFile(arg1, 0);
    FindBlockPLTTAndInit(temp_r0, &sp4);
    temp_r0_2 = M2C_FIELD(sp4, u32 *, 8);
    if (var_r5 == 0) {
        var_r5 = temp_r0_2;
    }
    if (var_r5 > temp_r0_2) {
        var_r5 = temp_r0_2;
    }
    if (M2C_FIELD(arg0, s32 *, 4) == 0) {
        AllocDynamicBuffer(arg0, var_r5 >> 1);
    }
    LoadPaletteData(arg0, arg2, M2C_FIELD(sp4, s32 *, 0xC), arg3, var_r5);
    if (temp_r0 != 0) {
        FreeHeapLocked(temp_r0);
    }
    return var_r5;
}

