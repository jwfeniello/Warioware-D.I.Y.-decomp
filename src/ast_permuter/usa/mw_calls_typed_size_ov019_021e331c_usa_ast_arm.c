/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorPromptButton ov019_021e331c_usa_ast
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc_a4
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptPositions_02038a28 target_02038a28
#define SetEditorPanelInputDisabled target_021e31d0
#define InitEditorLayout target_021e943c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0220b5e0;
extern s32 gMessageBank;
extern s32 target_021a2c24;
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32);
void ActivateButtonAndPlaySound();
void ConfigurePromptPositions_02038a28();
void SetEditorPanelInputDisabled();
void InitEditorLayout();

void HandleEditorPromptButton(void *arg0, void *arg1)
{
  Copy2 local_20_2;
  Copy2 local_18_2;
  s32 outgoing_14;
  s32 outgoing_10;
  s32 outgoing_c;
  s32 outgoing_8;
  s32 outgoing_4;
  s32 outgoing_0;
  s32 temp_r2;
  s8 *temp_r2_2;
  outgoing_0 = 0;
  ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, outgoing_0);
  if (target_021a2c24 == 1)
  {
    InitEditorLayout(arg0);
    return;
  }
  SetEditorPanelInputDisabled(arg0, 1);
  *((s32 *) (&local_18_2.word[0])) = *((s32 *) (((u8 *) (&target_0220b5e0)) + 0x460));
  *((s32 *) (&local_18_2.word[1])) = (*((s32 *) (((u8 *) (&target_0220b5e0)) + 0x464))) - 0x70;
  *((s32 *) (&local_20_2.word[0])) = *((s32 *) (((u8 *) (&target_0220b5e0)) + 0x468));
  temp_r2 = (*((s32 *) (((u8 *) (&target_0220b5e0)) + 0x46C))) - 0x70;
  *((s32 *) (&local_20_2.word[1])) = temp_r2;
  temp_r2_2 = GetMessageString(&gMessageBank, 0x140056, temp_r2, *((s32 *) (((u8 *) (&target_0220b5e0)) + 0x468)));
  outgoing_0 = *((s32 *) (&local_20_2.word[0]));
  outgoing_4 = *((s32 *) (&local_20_2.word[1]));
  outgoing_8 = *((s32 *) (&local_18_2.word[0]));
  outgoing_c = *((s32 *) (&local_18_2.word[1]));
  outgoing_10 = *((s32 *) (((u8 *) (&target_020bfc00)) + 0));
  outgoing_14 = *((s32 *) (((u8 *) (&target_020bfc00)) + 4));
  ConfigurePromptPositions_02038a28(arg0, arg0 + 0x299C, (s32) temp_r2_2, 0x280, local_20_2, local_18_2, *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0)));
}

