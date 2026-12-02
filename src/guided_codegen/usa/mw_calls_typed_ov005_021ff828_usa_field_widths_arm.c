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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_02005bb0();
 target_0200aa2c();
 target_0200ea20();
 target_020186dc();
 target_02018744();
 target_0201896c();
 target_02018c48();
 target_020199fc();
 target_02019c64();
 target_0201db08();
 target_020387d4();
 target_021e5a34();
 target_021e6cbc();
 target_021fc004();
 target_021ff514();
 target_021ff8f0();
 target_021ff934();
 target_021ffddc();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205fa0;
extern s32 target_021ff998();
extern void *target_021a2b34;
s32 target_0201d91c();
s32 target_0201daf4();
s32 target_0201dc28();
s32 target_0201dc54();
s32 target_0201dc78();
s32 target_0201e1ac();
s32 target_020b4174();
s32 target_021fe940();
s32 target_0220286c();
s32 target_02202b54();
s32 target_02202b90();
u32 target_0201e204();

s32 ov005_021ff828_usa_field_widths(void *arg0) {
    s32 temp_r0;

    temp_r0 = VOL_FIELD(VOL_FIELD(arg0, void **, 0x28E7C), s32 *, 0x10);
    switch(temp_r0){case 0:case 4:return 1; default:return 0;}
}
