/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferWorkerCommand ov005_021f2514_usa_ast
#define GetTransferContext_020263b8 target_020263b8
#define Call_QueueWorkerCommand1 target_02026814
#define GetCappedSceneCounter target_021f08d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK target_02203b08;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern s32 target_02203b80;
extern void *target_021a2b90;
s32 Call_QueueWorkerCommand1(s32, M2C_UNK *, void *, s32, u8 *);
u32 GetCappedSceneCounter(s32);

void QueueTransferWorkerCommand(void *arg0)
{
  s8 *new_var;
  s32 *temp_r0;
  void *temp_r5;
  void *temp_r7;
  temp_r0 = GetTransferContext_020263b8();
  temp_r5 = target_021a2b90 + 0x1D58;
  *((s32 *) (((u8 *) temp_r5) + 8)) = 0;
  *((M2C_UNK **) (((u8 *) target_021a2b90) + 0x8C0)) = &target_02203b08;
  *((s32 *) (((u8 *) target_021a2b90) + 0x8C4)) = 0;
  temp_r7 = target_021a2b90;
  new_var = (s8 *) (((u8 *) temp_r7) + 0x8C8);
  *new_var = (s8) (GetCappedSceneCounter((s32) arg0) + 0x64);
  *((M2C_UNK **) (((u8 *) target_021a2b90) + 0x8D0)) = &target_02203b68;
  *((s32 *) (((u8 *) target_021a2b90) + 0x8D4)) = 2;
  *((s32 *) (((u8 *) target_021a2b90) + 0x8D8)) = (s32) (*((s32 *) (((u8 *) temp_r5) + 0x10)));
  Call_QueueWorkerCommand1((s32) temp_r0, &target_02203b80, target_021a2b90 + 0x8C0, 2, temp_r5 + 4);
  *((Copy2 *) (((u8 *) arg0) + 0x2588)) = *((const Copy2 *) (((u8 *) (&target_02204fa0)) + 0x6d0));
}

