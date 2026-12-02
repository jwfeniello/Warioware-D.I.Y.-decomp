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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK target_02005ba4();
M2C_UNK target_0200aa2c();
M2C_UNK target_0200c084();
M2C_UNK target_0200c250();
M2C_UNK target_02038290();
M2C_UNK target_020386ec();
M2C_UNK target_020956d8();
M2C_UNK target_021f9d50();
M2C_UNK target_021fbcd8();
M2C_UNK target_021fc004();
M2C_UNK target_021fc350();
M2C_UNK target_021fc71c();
M2C_UNK target_021fcb2c();
M2C_UNK target_0220185c();
M2C_UNK target_0220193c();
M2C_UNK target_02201e48();
M2C_UNK target_022026c4();
M2C_UNK target_0220276c();
M2C_UNK target_02202800();
M2C_UNK target_02202954();
M2C_UNK target_02202e40();
M2C_UNK target_02202f1c();
M2C_UNK target_022034c8();
M2C_UNK target_02203508();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205200;
extern M2C_UNK target_02205340;
extern M2C_UNK target_022057d0;
extern M2C_UNK target_02205908;
extern M2C_UNK target_02205950;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_022063d0;
extern s32 target_021a2b80;
extern s32 target_021a2b84;
extern s32 target_021a2bb8;
extern s32 target_021a2bc8;
extern s32 target_021a2bd0;
extern s32 target_021a2bd8;
extern s32 target_021ed7dc();
extern s32 target_021eda80();
extern s32 target_021ee264();
extern s8 *target_021a2b90;
s32 target_0200c3cc();
s32 target_021ee154();
s32 target_021fc1d8();
s32 target_021fc664();
s32 target_022013c0();
s32 target_02202524();
s32 target_02202904();
s32 target_02202ae0();
u16 * target_02088374();
void * target_021ed528();
void * target_021fc8ec();

void ov005_021ee460_usa_coord_pairs(void *arg0) {
    Copy2 local_0_2;


    void *temp_r5;

    target_021fc350(arg0, M2C_FIELD(&target_02205908, const Copy2 *, 0x0));
    target_0200c250(arg0 + 0x28CC8, 0xB, target_021ee154(arg0));
    temp_r5 = target_021fc8ec(arg0, 1);
    target_0200c084(arg0 + 0x28CC8, target_0200c3cc(&target_021a2760, 0x7003D));
    target_021fcb2c(arg0, M2C_FIELD(arg0, s32 *, 0x28CCC), temp_r5, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x960);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    target_020386ec(arg0, temp_r5, local_0_2);
    target_02005ba4(arg0 + 0x4BB80, 0x26);
}
