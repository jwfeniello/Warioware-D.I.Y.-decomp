/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptPosIfIdle ov005_021eb990_usa_ast
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define SetTransferPromptCallback target_021fc004_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
s32 MarkTransferPromptRequestAndCheckIdle(void);

void SetTransferPromptPosIfIdle(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  if (MarkTransferPromptRequestAndCheckIdle() != 0)
  {
    *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0xB00));
    *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0xB04))) - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
  }
}

