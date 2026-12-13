/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTransferPromptFromContext ov005_022010cc_usa_related_routine
#define ClearTransferPromptIfIdle target_021fc6c4
#define GetTransferContext_020263b8 target_020263b8_a0
#define ClearTransferContextFlags target_022003f0_a1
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
extern void ClearTransferContextFlags(void *);

void StartTransferPromptFromContext(void *arg0)
{
  extern void SetTransferPromptCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  if (ClearTransferPromptIfIdle() == 0)
  {
    GetTransferContext_020263b8(); ClearTransferContextFlags(arg0);
    *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_02204fa0)) + 0x350));
    *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_02204fa0)) + 0x354))) - 0x70;
    SetTransferPromptCallback(arg0, 1, local_0_2);
  }
}
