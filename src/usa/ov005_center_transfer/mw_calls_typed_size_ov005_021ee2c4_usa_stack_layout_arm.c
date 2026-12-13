/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginTransferPromptTransitionStep ov005_021ee2c4_usa_stack_layout
#define ReplaceTransferPromptCallback target_021fc664_a2444853730
#define BeginTransferPromptTransition target_021ee264_a3935904891
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct {
  u32 word[2];
} Copy2;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205340;
extern s32 target_021a2bd8;

void BeginTransferPromptTransitionStep(void *arg0) {
  extern s32 ReplaceTransferPromptCallback(void *, Copy2);
  extern void BeginTransferPromptTransition(void *, Copy2);
  Copy2 local_0_2;

  if ((ReplaceTransferPromptCallback(
           arg0, M2C_FIELD(&target_02205340, const Copy2 *, 0x0)) != 0) &&
      (M2C_FIELD(arg0, u8 *, 0x2551) != 0)) {
    if (target_021a2bd8 == 0) {
      (*(s32 *)&local_0_2.word[0]) = M2C_FIELD(&target_02204fa0, s32 *, 0x9A0);
      (*(s32 *)&local_0_2.word[1]) = M2C_FIELD(&target_02204fa0, s32 *, 0x9A4);
    } else {
      (*(s32 *)&local_0_2.word[0]) = M2C_FIELD(&target_02204fa0, s32 *, 0x998);
      (*(s32 *)&local_0_2.word[1]) = M2C_FIELD(&target_02204fa0, s32 *, 0x99C);
    }
    BeginTransferPromptTransition(arg0, local_0_2);
  }
}
