/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptCallbackClearFlag_021f6924 ov005_021f6924_usa_ast
#define SetTransferPromptCallback target_021fc004_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;

void SetTransferPromptCallbackClearFlag_021f6924(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  *((u8 *) (((u8 *) arg0) + 0x264C)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x264C))) & (~0x80));
  *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x578));
  *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x57C))) - 0x70;
  SetTransferPromptCallback(arg0, 1, local_0_2);
}

