/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MD5Encode ov030_022291d0_usa_m2c_sweep_sp2p4_frame_58
#define MY_MD5Init target_0222880d
#define MY_MD5Update target_02228835
#define MY_MD5Final target_022288ad
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern s32 MY_MD5Init();
extern s32 MY_MD5Update();
extern s32 MY_MD5Final();

/* The MD5 digest of a block. */
void MD5Encode(u8 *digest, const void *data, u32 length) {
    struct {
        u32 words[22];
    } context;

    MY_MD5Init(&context);
    MY_MD5Update(&context, data, length);
    MY_MD5Final(digest, &context);
}
