/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferSelectionPreview ov005_021fae40_usa_ast
#define SetTransferSelectionPreview target_02201e48
#define ConfigureTransferTransition target_0220276c
#define IsCurrentEditorCellType target_02206328
#define PlaySoundEffect target_02005ba4
#define SetWidgetSpritePriority target_0200a90c
#define SetSpriteAnimationIndex target_0200aa2c
#define ClampInt_021f384c target_021f384c
#define StartTransferPromptAnimation target_02202800
#define ConfigureTransferSceneLayers target_021fa5b0
#define IsTransferEntryIdMismatched target_021fb094
#define IsTransferStateActive target_021fbc44
#define IsTransferIdleFlagClear target_0220286c
#define SetControlVisibility target_0200ea20
#define ChangeTransferPanel target_021fbe44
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
M2C_UNK PlaySoundEffect();
M2C_UNK SetWidgetSpritePriority();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK ClampInt_021f384c();
M2C_UNK SetTransferSelectionPreview();
M2C_UNK ConfigureTransferTransition();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_02203c80;
extern M2C_UNK target_02205fa0;
extern M2C_UNK IsCurrentEditorCellType;
extern s32 ConfigureTransferSceneLayers();
extern s32 IsTransferEntryIdMismatched();
s32 IsTransferStateActive();
s32 IsTransferIdleFlagClear();
u32 SetControlVisibility();
void target_021fb0bc();
void ChangeTransferPanel();


void ShowTransferSelectionPreview(void *arg0, s32 arg1, s8 arg2, s8 arg3)
{
  u8 *new_var;
  new_var = (u8 *) arg0;
  *((s32 *) (new_var + 0x25FC)) = arg1;
  if ((*((u8 *) (new_var + 0x2620))) == 0)
  {
    *((s32 *) (new_var + 0x2608)) = 0;
  }
  *((s32 *) (new_var + 0x260C)) = -0x1E;
  *((s32 *) (new_var + 0x2610)) = 0;
  *((s32 *) (new_var + 0x2614)) = 1;
  *((s32 *) (new_var + 0x2618)) = 0;
  *((s8 *) (new_var + 0x261C)) = 1;
  *((s8 *) (new_var + 0x261D)) = arg2;
  *((s8 *) (new_var + 0x261E)) = arg3;
  *((s8 *) (new_var + 0x261F)) = 0;
  *((Copy2 *) (new_var + 0x2600)) = *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0));
  if ((*((u8 *) (new_var + 0x2620))) == 0)
  {
    ConfigureTransferTransition(arg0, *((const Copy2 *) (((u8 *) (&IsCurrentEditorCellType)) + 0x0)), 0, 1, 0);
    SetTransferSelectionPreview(arg0, 0, 0, 0);
  }
  else
  {
    target_021fb0bc(arg0);
  }
  *((u8 *) (new_var + 0x2620)) = 1U;
}



