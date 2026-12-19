/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_Alloc ov030_02224de0_usa_context
#define aoss_Free ov030_02224df8_usa_context
/* NAMES END */

typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK (*target_02253f8c)(s32);
extern s32 (*target_02253f80)(s32);

s32 aoss_Alloc(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        return target_02253f80(arg1);
    }
    return 0;
}

void aoss_Free(s32 arg0, s32 arg1) {
    target_02253f8c(arg1);
}

