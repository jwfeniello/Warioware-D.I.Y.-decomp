/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPreviewPageAndAnimate ov013_021e00c4_usa_related_routine
#define SelectPreviewScenePage target_021e0110
#define SetAnimationCallback target_0200ee5c_a2268080218
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_021e3440;
void SelectPreviewScenePage(void *);

void SelectPreviewPageAndAnimate(void *arg0)
{
  extern void SetAnimationCallback(void *, s32, Copy2);
  Copy2 local_0_2;
  SelectPreviewScenePage(arg0);
  *((s32 *) (&local_0_2.word[0])) = *((s32 *) (((u8 *) (&target_021e3440)) + 0));
  *((s32 *) (&local_0_2.word[1])) = (*((s32 *) (((u8 *) (&target_021e3440)) + 4))) - 0x70;
  SetAnimationCallback((u8 *)arg0+0x6470, 0, local_0_2);
}
