/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MY_MD5Init target_0222880d
#define MY_MD5Update target_02228835
#define MY_MD5Final target_022288ad
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern s32 MY_MD5Init();
extern s32 MY_MD5Update();
extern s32 MY_MD5Final();

void ov030_022291d0_usa_m2c_sweep_sp2p4_frame_58(M2C_UNK *arg0, M2C_UNK *arg1, u32 arg2) {
    struct {
        u32 sp0;
        u8 pad_4[84];
    } frame;

    MY_MD5Init(&frame.sp0);
    MY_MD5Update(&frame.sp0, arg1, arg2);
    MY_MD5Final(arg0, &frame.sp0);
}

