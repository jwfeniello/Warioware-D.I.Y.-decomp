/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define compute_challenge_response main_020716f4_usa_m2c_stackargs_composed
#define Strlen_020ab40c target_020ab40c
#define gs_encode target_020714bc
#define gs_encrypt target_02071580
#define strcpy target_020ab428
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 Strlen_020ab40c();
void gs_encode();
void gs_encrypt();
void strcpy();

void compute_challenge_response(s32 *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    struct {
        s32 sp0;
        u8 pad_4[64];
    } frame;

    if (arg3 < 1) {
        return;
    }
    if (arg3 > 0x41) {
        return;
    }
    if ((s8) arg2[arg3 - 1] != 0) {
        return;
    }
    strcpy(&frame.sp0, (s8 *) arg2);
    gs_encrypt((s32) (((void *)arg0) + 0x44), Strlen_020ab40c((u8 *) (((void *)arg0) + 0x44)), &frame.sp0, arg3 - 1);
    gs_encode((u8 *) &frame.sp0, arg3 - 1, &arg1[M2C_FIELD(arg1, s32 *, 0x578)]);
    M2C_FIELD(arg1, s32 *, 0x578) = (s32) (M2C_FIELD(arg1, s32 *, 0x578) + (Strlen_020ab40c(&arg1[M2C_FIELD(arg1, s32 *, 0x578)]) + 1));
}

