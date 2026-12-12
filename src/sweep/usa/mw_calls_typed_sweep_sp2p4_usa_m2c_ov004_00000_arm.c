/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMenuWidgetArrays ov004_021de4e0_usa_m2c_sweep_sp2p4_byte
#define LoadResourceAndBindAnimation ov004_021de674_usa_m2c_sweep_sp2p4_byte
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructArrayElements target_020b5f70
#define LoadTwoResources target_0200136c
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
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
 ConstructImageBuffer();
 DestructImageBuffer();
 LoadTwoResources();
 NNS_G2dFontInitAuto();
 ConstructArrayElements();
extern M2C_UNK target_021f0d98;
extern M2C_UNK target_021f0da0;
s32 LoadFile();

void * ConstructMenuWidgetArrays(void *arg0) {
    ConstructArrayElements(arg0, 2, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructArrayElements(((void *)arg0) + 0x50, 0x28, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructArrayElements(((void *)arg0) + 0x690, 8, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(((void *)arg0) + 0x7D0);
    M2C_FIELD(arg0, s32 *, 0x8C4) = 0;
    return arg0;
}

void LoadResourceAndBindAnimation(void *arg0) {
    LoadTwoResources(&target_021f0d98);
    M2C_FIELD(arg0, s32 *, 0x8C4) = LoadFile(&target_021f0da0, 0);
    NNS_G2dFontInitAuto(((void *)arg0) + 0x8BC, M2C_FIELD(arg0, s32 *, 0x8C4));
}

