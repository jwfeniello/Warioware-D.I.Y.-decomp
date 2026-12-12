/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementTransferCountAndPrompt ov005_021e5570_usa_shared_context
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define SetTransferPromptCallback target_021fc004_a2268080218
#define ConfigureTransferTransition target_0220276c_a1051944562
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct {
  u32 word[2];
} Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gSaveManagerHigh;
extern M2C_UNK target_02206080;
extern u32 target_021a59e4;

void IncrementTransferCountAndPrompt(void *arg0) {
  u32 *context = &target_021a59e4;

  extern void SetTransferPromptCallback(void *, s32, Copy2);
  extern void ConfigureTransferTransition();
  u32 temp_r0;

  temp_r0 = (*context) + 1;
  (*context) = temp_r0;
  if (temp_r0 > 0x270FU) {
    (*context) = 0x270F;
  }
  M2C_FIELD(&gSaveManagerHigh, s8 *, 0xB08) = 1;
  ConfigureTransferTransition(
      arg0, M2C_FIELD(&target_02206080, const Copy2 *, 0x0), 1U, 1, 1);
  SetTransferPromptCallback(arg0, 0,
                              M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
}
