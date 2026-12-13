/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyCanvasPixelRegion main_02014d5c_usa_m2c_abi_sweep_sp2p4_natural
#define FreeHeapLocked target_0200274c
#define AllocWithFlags target_02002730
#define MemFill32 target_02095568
#define GetCanvasPixel target_01ff8a38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK FreeHeapLocked();
M2C_UNK MemFill32();
s8 GetCanvasPixel();
void * AllocWithFlags();

void CopyCanvasPixelRegion(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    if (M2C_FIELD(arg0, void **, 0x6C) != NULL) {
        FreeHeapLocked();
        M2C_FIELD(arg0, void **, 0x6C) = NULL;
    }
    if (M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        FreeHeapLocked();
        M2C_FIELD(arg0, s32 *, 0x70) = 0;
    }
    if (M2C_FIELD(arg0, void **, 0x64) != NULL) {
        FreeHeapLocked();
        M2C_FIELD(arg0, void **, 0x64) = NULL;
    }
    if (M2C_FIELD(arg0, void **, 0x68) != NULL) {
        FreeHeapLocked();
        M2C_FIELD(arg0, void **, 0x68) = NULL;
    }
    if (M2C_FIELD(arg0, s32 *, 0x28) == 0) {
        return;
    }
    if (arg1 < (s32) M2C_FIELD(arg0, s32 *, 0x18)) {
        return;
    }
    if (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0x1C)) {
        return;
    }
    if (arg2 < (s32) M2C_FIELD(arg0, s32 *, 0x20)) {
        return;
    }
    if (arg2 >= (s32) M2C_FIELD(arg0, s32 *, 0x24)) {
        return;
    }
    M2C_FIELD(arg0, void **, 0x64) = AllocWithFlags(0x10000, 0);
    M2C_FIELD(arg0, void **, 0x68) = AllocWithFlags(0x10000, 0);
    M2C_FIELD(arg0, void **, 0x6C) = AllocWithFlags(M2C_FIELD(arg0, s32 *, 0x10) * (M2C_FIELD(arg0, s32 *, 0xC) * 8) * 8, 0);
    M2C_FIELD(arg0, s32 *, 0x74) = (s32) GetCanvasPixel(arg0, arg1, arg2);
    M2C_FIELD(arg0, s32 *, 0x78) = arg3;
    MemFill32(0, M2C_FIELD(arg0, void **, 0x6C), M2C_FIELD(arg0, s32 *, 0x10) * (M2C_FIELD(arg0, s32 *, 0xC) * 8) * 8);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x68), s16 *, 0) = (s16) arg1;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x68), s16 *, 2) = (s16) arg2;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x68), s16 *, 4) = -1;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x68), s16 *, 6) = -1;
    M2C_FIELD(arg0, u8 *, 0x7C) = arg4;
}

