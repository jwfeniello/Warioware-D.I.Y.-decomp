/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitStaticObjectsWithAtExit target_020a78f4
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
#define MemCopyBytes target_020a8c44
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_02050520();
 target_0205052c();
 target_02050538();
 target_020506bc();
 target_02050c60();
 target_02051a64();
 target_02051af0();
 target_02059fc8();
 InitStaticObjectsWithAtExit();
 MemCopyBytes();
 DestructAndReturnSelf_020a8cb0();
extern M2C_UNK target_020ba5b8;
extern M2C_UNK target_020ba5bc;
extern M2C_UNK target_020ba5c0;
extern M2C_UNK target_021cca7c;
extern M2C_UNK target_021ccc98;
extern M2C_UNK target_021ccc9c;
extern M2C_UNK target_021ccca0;
extern M2C_UNK target_021ccca4;
extern s32 target_02051608();
s32 target_020504d8();
s32 target_020504fc();
s32 target_0205068c();
s32 target_02052928();
s32 target_02053140();
s32 target_02053184();
void target_02051614();

void main_02051628_usa_field_widths(void) {
    M2C_UNK *temp_r0;

    temp_r0 = target_02051608();
    if (VOL_FIELD(temp_r0, s32 *, 0xC) != 0) {
        do {
            target_020506bc(0x64);
        } while (VOL_FIELD(temp_r0, s32 *, 0xC) != 0);
    }
    if (target_020504d8(temp_r0) == 1) {
        if (VOL_FIELD(temp_r0, s32 *, 4) == 0) {
            target_02050520((u8 *)temp_r0 + 0x10);
            InitStaticObjectsWithAtExit(target_02051614);
            VOL_FIELD(temp_r0, s32 *, 4) = 1;
        }
        target_0205052c((u8 *)temp_r0 + 0x10);
        target_02050538((u8 *)temp_r0 + 0x10);
        if (VOL_FIELD(temp_r0, s32 *, 0xC) != 0) {
            do {
                target_020506bc(0x64);
            } while (VOL_FIELD(temp_r0, s32 *, 0xC) != 0);
        }
        DestructAndReturnSelf_020a8cb0((u8 *)temp_r0 + 0x28, 0, 0xA0);
        target_02059fc8();
        VOL_FIELD(temp_r0, s32 *, 8) = 1;
        return;
    }
    if (VOL_FIELD(temp_r0, s32 *, 4) == 0) {
        do {
            target_020506bc(0x64);
        } while (VOL_FIELD(temp_r0, s32 *, 4) == 0);
    }
    target_0205052c((u8 *)temp_r0 + 0x10);
    target_02050538((u8 *)temp_r0 + 0x10);
    if (VOL_FIELD(temp_r0, s32 *, 8) != 0) {
        return;
    }
    do {
        target_020506bc(0x64);
    } while (VOL_FIELD(temp_r0, s32 *, 8) == 0);
}
