/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyMathOpField ov001_021dfb54_usa_recovered_operand
#define MathOp208f764ThenConvert target_0208f6e8
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define ConfigurePromptActions_02038290 target_02038290
#define SceneDestructor_021de6d8 target_021de6d8
#define DeletingSceneDestructor_021de844 target_021de844
#define InitSceneAndPlaySound target_021de9b8
#define UpdateSceneScrollOffset_021dea00 target_021dea00
#define CallMember38Virtual08_021dea58 target_021dea58
#define DisplayMenuDateAndTime target_021e014c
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


 RequestSceneMode();
 SetSceneDirtyFlag();
 ConfigurePromptActions_02038290();
 SceneDestructor_021de6d8();
 DeletingSceneDestructor_021de844();
 InitSceneAndPlaySound();
 UpdateSceneScrollOffset_021dea00();
 CallMember38Virtual08_021dea58();
 DisplayMenuDateAndTime();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021e0580;
extern M2C_UNK target_021e0994;
extern M2C_UNK target_021e0c94;
extern s32 target_021a2b88;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2c60;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
s32 MathOp208f764ThenConvert(s32);

void ApplyMathOpField(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;

    M2C_FIELD(arg0, s32 *, 0x448C) = (s32) (M2C_FIELD(arg0, s32 *, 0x448C) + (0x800 - (M2C_FIELD(arg0, s32 *, 0x4494) << 7)));
    temp_r0 = MathOp208f764ThenConvert(M2C_FIELD(arg0, s32 *, 0x448C));
    M2C_FIELD(&target_020c94f4, s32 *, 0x19C) = temp_r0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1A0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1A4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1A8) = temp_r0;
    M2C_FIELD(arg0, s32 *, 0x4490) = (s32) (M2C_FIELD(arg0, s32 *, 0x4490) + (0x800 - (M2C_FIELD(arg0, s32 *, 0x4494) << 7)));
    temp_r0_2 = MathOp208f764ThenConvert(M2C_FIELD(arg0, s32 *, 0x4490));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1BC) = temp_r0_2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1C8) = temp_r0_2;
    M2C_FIELD(arg0, s32 *, 0x4494) = (s32) (M2C_FIELD(arg0, s32 *, 0x4494) + 1);
}
