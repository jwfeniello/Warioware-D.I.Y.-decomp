/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AbortProgram main_020a78d0_usa_context
#define RunExitHandlersThenExit target_020a79c8
#define RaiseSignal target_020ab2dc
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


 RunExitHandlersThenExit();
 RaiseSignal();
extern M2C_UNK target_021ddc70;

void AbortProgram(void) {
    RaiseSignal(1);
    M2C_FIELD(&target_021ddc70, s32 *, 0xC) = 1;
    RunExitHandlersThenExit(1);
}

