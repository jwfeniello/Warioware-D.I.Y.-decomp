/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishRoundAndStartCursorTransition ov002_021e4fc8_usa_pair_parameter
#define HideTransferPromptControls target_020387d4
#define StartCursorTransition target_021e63c8_a3935904891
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
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021ef7c0;
void HideTransferPromptControls();

void FinishRoundAndStartCursorTransition(void *arg0) {
  extern void StartCursorTransition(void *, Copy2, int);
  Copy2 local_0_2;

  HideTransferPromptControls();
  M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
  local_0_2 = M2C_FIELD(&target_021ef7c0, const Copy2 *, 0x258);
  local_0_2.word[1] -= 0x70;
  StartCursorTransition(arg0, local_0_2, 0);
}
