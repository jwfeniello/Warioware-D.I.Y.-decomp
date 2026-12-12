/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptPosAndClearPreview ov005_021e66b8_usa_ast
#define SetTransferSelectionPreview target_02201e48
#define SetTransferPromptCallback target_021fc004_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205fa0;
void SetTransferSelectionPreview(void *, s32, s32, u32);

void SetTransferPromptPosAndClearPreview(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02205fa0)) + 0x10));
  *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02205fa0)) + 0x14))) - 0x70;
  SetTransferPromptCallback(arg0, 1, local_0_2);
  SetTransferSelectionPreview(arg0, 0, 0, 0U);
}

