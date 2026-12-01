/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


 target_02036bdc_a1000();
 target_021e5cbc();
 target_021e6204();
 target_021e660c();
 target_021e7848_a1002();
s32 target_02203b4c_a1003();
s32 target_02203e34_a1004();
u8 target_021e6890_a1001();



void ov005_021e6804_eur_family(void *arg0) {
    u8 temp_r5;

    if (target_02203b4c_a1003() == 0) {
        return;
    }
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1BC) << 0x1C) >> 0x1F) != 0) {
        temp_r5 = target_021e6890_a1001(M2C_FIELD(arg0, void **, 0x299fc), 0);
        if (target_02203e34_a1004(arg0) == 0) {
            return;
        }
        if ((u32) (temp_r5 - 1) > 1U) {
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x2534) < 0x3C) {
            return;
        }
        target_02036bdc_a1000(arg0);
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) | 0x80);
        return;
    }
    target_021e7848_a1002(arg0);
}
