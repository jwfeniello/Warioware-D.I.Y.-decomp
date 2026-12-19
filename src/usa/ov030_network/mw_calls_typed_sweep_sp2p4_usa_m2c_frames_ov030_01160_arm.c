/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Copy32 target_02095540
#define DWCi_GetParam2_ target_0222de88
#define DWCi_TSKlForm target_02244b80
#define AccessPointCreate target_0220c300
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK Copy32();
M2C_UNK target_0220c7c4();
M2C_UNK DWCi_GetParam2_();
M2C_UNK DWCi_TSKlForm();
extern M2C_UNK target_0223a6ec;
extern M2C_UNK target_0224ee24;
extern s8 target_0225577c;
s32 AccessPointCreate();
void * target_0223c5d8();

void ov030_0223a49c_usa_m2c_sweep_sp2p4_frame_10(void) {
    struct {
        s32 sp0;
        M2C_UNK sp4;
        u8 pad_8[6];
        s8 spE;
        u8 pad_f[1];
    } frame;

    s32 temp_r0;
    void *temp_r4;

    temp_r4 = target_0223c5d8();
    Copy32(&target_0224ee24, &frame.sp4, 0xC);
    DWCi_GetParam2_(0, &frame.sp0);
    if (frame.sp0 == 2) {
        frame.spE = 4;
    } else {
        frame.spE = M2C_FIELD(temp_r4, u8 *, 0xF4) + 1;
    }
    temp_r0 = AccessPointCreate(&frame.sp4);
    M2C_FIELD(&target_0225577c, s32 *, 4) = temp_r0;
    if ((temp_r0 != 0) && (frame.sp0 == 0)) {
        target_0220c7c4(M2C_FIELD(temp_r4, u8 *, 0xF4), temp_r4);
    }
    DWCi_TSKlForm(0, &target_0223a6ec, 0, 0x78);
}

