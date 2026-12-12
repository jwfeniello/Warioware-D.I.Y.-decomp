/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitGraphicsFrameAndShowPrompt ov017_021ed890_usa_m2c
#define SetEnabledTrue ov017_021edb3c_usa_m2c
#define CallRefreshGraphicsEditorState ov017_021ee1e8_usa_m2c
#define SetEnabledFalse ov017_021ede4c_usa_m2c
#define RefreshGraphicsEditorState target_021eca68
#define DrawObjectSizeChange_021eda54 target_021eda54
#define SetObjectAnimationByte target_02031070
#define SetPromptTextImmediate target_02039814
#define GetMessageString target_0200c3cc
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


 SetObjectAnimationByte();
 SetPromptTextImmediate();
 RefreshGraphicsEditorState();
 DrawObjectSizeChange_021eda54();
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
extern s32 target_021a2c8c;
s32 GetMessageString();

void CommitGraphicsFrameAndShowPrompt(void *arg0) {
    SetObjectAnimationByte(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c, (u8) M2C_FIELD(arg0, s32 *, 0x1CDB4));
    SetPromptTextImmediate(arg0, GetMessageString(&target_021a2760, 0xF002C));
    RefreshGraphicsEditorState(arg0);
}

void SetEnabledTrue(s32 arg0) {
    DrawObjectSizeChange_021eda54(arg0, 1);
}

void CallRefreshGraphicsEditorState(void) {
    RefreshGraphicsEditorState();
}

void SetEnabledFalse(s32 arg0) {
    DrawObjectSizeChange_021eda54(arg0, 0);
}

