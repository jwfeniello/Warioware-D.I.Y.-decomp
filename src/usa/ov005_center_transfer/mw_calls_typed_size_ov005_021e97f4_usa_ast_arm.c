/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferPromptIdleRequest ov005_021e97f4_usa_ast
#define SetTransferPromptCallback target_021fc004_a2268080218
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define IsTransferIdleFlagSet target_022028b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
s32 MarkTransferPromptRequestAndCheckIdle(void);
s32 IsTransferIdleFlagSet(void *);

void CheckTransferPromptIdleRequest(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  if ((MarkTransferPromptRequestAndCheckIdle() != 0) && (IsTransferIdleFlagSet(arg0) != 0))
  {
    SetTransferPromptCallback(arg0, 0, *((const Copy2 *) (((u8 *) (&gNoCallback)) + 0x0)));
    *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x540));
    *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x544))) - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
    *((u8 *) (((u8 *) arg0) + 0x264C)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x264C))) | 0x80);
  }
}

