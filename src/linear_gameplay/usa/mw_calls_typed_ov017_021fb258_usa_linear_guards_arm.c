/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameCopyOrResize ov017_021fb258_usa_linear_guards
#define GetObjectAnimationByte target_02030fec
#define OpenFrameCopyGrid target_021fa038
#define OpenFrameResizeScreen target_021fa688
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 GetObjectAnimationByte(s32, u32);
extern u8 target_021a2ba4[];
extern u8 target_021a2c64[];
extern u8 target_021cb850[];
extern void OpenFrameCopyGrid(void *);
extern void OpenFrameResizeScreen(void *);

void OpenFrameCopyOrResize(s32 arg0) {
    u32 value0;
    u32 value1;
    s32 result2;
    u32 value3;
    u32 value4;
    s32 result5;
    value0 = *(u32 *)(((u32)target_021cb850));
    value1 = *(u32 *)(((u32)target_021a2c64));
    result2 = GetObjectAnimationByte(value0, value1);
    value3 = *(u32 *)(((u32)target_021cb850));
    value4 = *(u32 *)(((u32)target_021a2ba4));
    result5 = GetObjectAnimationByte(value3, value4);
    if (((u32)(result2) == (u32)(result5))) {
        OpenFrameCopyGrid((void *)(arg0));
        return;
    }
    OpenFrameResizeScreen((void *)(arg0));
    return;
}

