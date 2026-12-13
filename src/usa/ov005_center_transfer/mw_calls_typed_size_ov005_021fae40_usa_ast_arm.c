/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferSelectionPreview ov005_021fae40_usa_ast
#define SetTransferSelectionPreview target_02201e48
#define ConfigureTransferTransition target_0220276c
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetTransferSelectionPreview();
M2C_UNK ConfigureTransferTransition();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02206328;
void target_021fb0bc();

void ShowTransferSelectionPreview(void *arg0, s32 arg1, s8 arg2, s8 arg3)
{
  u8 *new_var;
  new_var = (u8 *) arg0;
  *((s32 *) (new_var + 0x25FC)) = arg1;
  if ((*((u8 *) (new_var + 0x2620))) == 0)
  {
    *((s32 *) (new_var + 0x2608)) = 0;
  }
  *((s32 *) (new_var + 0x260C)) = -0x1E;
  *((s32 *) (new_var + 0x2610)) = 0;
  *((s32 *) (new_var + 0x2614)) = 1;
  *((s32 *) (new_var + 0x2618)) = 0;
  *((s8 *) (new_var + 0x261C)) = 1;
  *((s8 *) (new_var + 0x261D)) = arg2;
  *((s8 *) (new_var + 0x261E)) = arg3;
  *((s8 *) (new_var + 0x261F)) = 0;
  *((Copy2 *) (new_var + 0x2600)) = *((const Copy2 *) (((u8 *) (&gNoCallback)) + 0x0));
  if ((*((u8 *) (new_var + 0x2620))) == 0)
  {
    ConfigureTransferTransition(arg0, *((const Copy2 *) (((u8 *) (&target_02206328)) + 0x0)), 0, 1, 0);
    SetTransferSelectionPreview(arg0, 0, 0, 0);
  }
  else
  {
    target_021fb0bc(arg0);
  }
  *((u8 *) (new_var + 0x2620)) = 1U;
}

