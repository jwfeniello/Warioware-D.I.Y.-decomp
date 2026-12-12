/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeMusicPlaybackPosition main_02034728_usa_branches
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u16 _s32_div_f();

void ComputeMusicPlaybackPosition(void *arg0, s32 arg1) {
    s32 temp_r0;
    u16 temp_r0_2;

    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        if (M2C_FIELD(arg0, s32 *, 0xC) & 1) {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x10);
            if (temp_r0 >= 0x5000) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 0x5000);
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
            if ((arg1 < 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x10) < 0)) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + 0xA000);
            }
        } else {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x10);
            if (temp_r0 >= 0xA000) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 0xA000);
            }
            if ((arg1 < 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x10) < 0)) {
                M2C_FIELD(arg0, s8 *, 0x18) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - 1);
                M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + 0x5000);
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
        }
    } else {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x10) >= 0x7800) {
            M2C_FIELD(arg0, s8 *, 0x18) = 1;
            M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1);
            M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 0x7800);
            if (!(M2C_FIELD(arg0, s32 *, 0xC) & 1)) {
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
        }
        if ((arg1 < 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x10) < 0)) {
            M2C_FIELD(arg0, s8 *, 0x18) = 1;
            M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) - 1);
            M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + 0x7800);
            if (M2C_FIELD(arg0, s32 *, 0xC) & 1) {
                M2C_FIELD(arg0, s32 *, 0) = (s32) M2C_FIELD(arg0, s32 *, 4);
            }
        }
    }
    temp_r0_2 = _s32_div_f(arg1 * M2C_FIELD(arg0, s32 *, 8), 0x78);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + temp_r0_2);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) + temp_r0_2);
}

