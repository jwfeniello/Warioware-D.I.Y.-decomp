/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferMode1Prompt ov005_02200f70_usa_related_routine
#define ClearTransferPromptIfIdle target_021fc6c4
#define GetTransferContext_020263b8 target_020263b8_a0
#define Transfer_Call02021ae8 target_02026584_a2
#define SetTransferPromptCallback target_021fc004_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;

extern int ClearTransferPromptIfIdle(void);
extern void *GetTransferContext_020263b8(void);
extern void Transfer_Call02021ae8(void *, int);

void StartTransferMode1Prompt(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  if (ClearTransferPromptIfIdle() == 0)
  {
    Transfer_Call02021ae8(GetTransferContext_020263b8(), 1);
    *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x3a8));
    *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x3ac))) - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
  }
}
