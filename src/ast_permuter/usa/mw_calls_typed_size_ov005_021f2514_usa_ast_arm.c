/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferWorkerCommand ov005_021f2514_usa_ast
#define GetTransferContext_020263b8 target_020263b8
#define Call_QueueWorkerCommand1 target_02026814
#define GetCappedSceneCounter target_021f08d0
#define Call_QueueWorkerCommand2 target_0202682c
#define Call_QueueWorkerCommand8 target_0202686c
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define DrawTransferMessageText target_021e452c
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferSceneLayers target_021fa5b0
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define SetTransferPromptEnabled target_02201bec
#define SetTransferSelectionPreview target_02201e48
#define StartTransferPromptAnimation target_02202800
#define HideTransferPanel target_02202e40
#define ShowTransferModeIndicator target_0220356c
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
M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_02203b08;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern s32 target_021a2760;
extern s32 target_02203b80;
extern void *target_021a2b90;
s32 Call_QueueWorkerCommand1(s32, M2C_UNK *, void *, s32, u8 *);
s32 Call_QueueWorkerCommand2(s32, M2C_UNK *, s32, void *, s32);
s32 Call_QueueWorkerCommand8(s32, void *, s32, s32, u8 *);
s32 target_021f478c(void *, s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 GetCappedSceneCounter(s32);
void SetControlVisibility(void *, s32);
void DrawTransferMessageText(void *, s32, s32);
void target_021f3d1c(void *, s32, s32, s32);
void SetTransferBrowserControlsVisibility(void *);
void ConfigureTransferSceneLayers(void *, s32);
void SetTransferPromptCallback(void *, s32, s32, s32);
void SetTransferDialogText(void *, s8 *, s32);
void SetTransferSlotEnabled(void *, s32, s32, s32);
void DisableAllTransferSlots(void *);
void SetTransferPromptEnabled(void *, s32, s8);
void SetTransferSelectionPreview(void *, s32, s32, u32);
void StartTransferPromptAnimation(void *, s32, s32);
void HideTransferPanel(void *);
void ShowTransferModeIndicator(void *, s32, s32);


void QueueTransferWorkerCommand(void *arg0)
{
  s8 *new_var;
  s32 *temp_r0;
  void *temp_r5;
  void *temp_r7;
  temp_r0 = GetTransferContext_020263b8();
  temp_r5 = target_021a2b90 + 0x1D58;
  *((s32 *) (((u8 *) temp_r5) + 8)) = 0;
  *((M2C_UNK **) (((u8 *) target_021a2b90) + 0x8C0)) = &target_02203b08;
  *((s32 *) (((u8 *) target_021a2b90) + 0x8C4)) = 0;
  temp_r7 = target_021a2b90;
  new_var = (s8 *) (((u8 *) temp_r7) + 0x8C8);
  *new_var = (s8) (GetCappedSceneCounter((s32) arg0) + 0x64);
  *((M2C_UNK **) (((u8 *) target_021a2b90) + 0x8D0)) = &target_02203b68;
  *((s32 *) (((u8 *) target_021a2b90) + 0x8D4)) = 2;
  *((s32 *) (((u8 *) target_021a2b90) + 0x8D8)) = (s32) (*((s32 *) (((u8 *) temp_r5) + 0x10)));
  Call_QueueWorkerCommand1((s32) temp_r0, &target_02203b80, target_021a2b90 + 0x8C0, 2, temp_r5 + 4);
  *((Copy2 *) (((u8 *) arg0) + 0x2588)) = *((const Copy2 *) (((u8 *) (&target_02204fa0)) + 0x6d0));
}



