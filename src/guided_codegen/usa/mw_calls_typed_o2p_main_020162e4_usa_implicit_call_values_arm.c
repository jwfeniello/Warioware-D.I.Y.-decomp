/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocCanvasFillBuffer main_020162e4_usa_implicit_call_values
#define FreeHeapLocked target_0200274c
#define MemFill32 target_02095568
#define AllocWithFlags target_02002730
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK FreeHeapLocked();
M2C_UNK MemFill32();
void * AllocWithFlags();

void AllocCanvasFillBuffer(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r1;
    s32 var_r3;

    if (M2C_FIELD(arg0, s32 *, 0x6C) != 0) {
        FreeHeapLocked(M2C_FIELD(arg0, s32 *, 0x6C));
        M2C_FIELD(arg0, s32 *, 0x6C) = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x70) != 0) {
        FreeHeapLocked(M2C_FIELD(arg0, s32 *, 0x70));
        M2C_FIELD(arg0, s32 *, 0x70) = 0;
    }
    if (M2C_FIELD(arg0, void **, 0x64) != NULL) {
        FreeHeapLocked(M2C_FIELD(arg0, void **, 0x64));
        M2C_FIELD(arg0, void **, 0x64) = NULL;
    }
    if (M2C_FIELD(arg0, void **, 0x68) != NULL) {
        FreeHeapLocked(M2C_FIELD(arg0, void **, 0x68));
        M2C_FIELD(arg0, void **, 0x68) = NULL;
    }
    M2C_FIELD(arg0, s32 *, 0x78) = arg1;
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) - M2C_FIELD(arg0, s32 *, 0x18));
    var_r3 = 1;
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(arg0, s32 *, 0x20));
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 1;
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x40);
    temp_r0 = (s32) (temp_r1 + ((u32) (temp_r1 >> 3) >> 0x1C)) >> 4;
    if (temp_r0 > 1) {
        var_r3 = temp_r0;
    }
    temp_r0_2 = var_r3 * 8;
    M2C_FIELD(arg0, s32 *, 0x48) = temp_r0_2;
    M2C_FIELD(arg0, void **, 0x64) = AllocWithFlags(temp_r0_2 * 4, 0);
    M2C_FIELD(arg0, void **, 0x68) = AllocWithFlags(M2C_FIELD(arg0, s32 *, 0x48) * 4, 0);
    MemFill32(0, M2C_FIELD(arg0, void **, 0x64), M2C_FIELD(arg0, s32 *, 0x48) * 4);
    MemFill32(0, M2C_FIELD(arg0, void **, 0x68), M2C_FIELD(arg0, s32 *, 0x48) * 4);
}
