/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructComicText ov028_021de4e0_usa_call
#define ShowControlsAndCloseDialogs ov028_021df4b4_usa_call
#define PlaySpritePressSound ov028_021df510_usa_call
#define JumpObjectMotionForward target_0200e4a4
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ConstructDisplayContainer target_0200fe84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundEffect();
extern int JumpObjectMotionForward();
extern int SetControlVisibility();
extern int ConstructDisplayContainer();

u32 * ConstructComicText(u32 *a1)
{
  ConstructDisplayContainer();
  *a1 = 0x20c07b4u;
  a1[54] = 0;
  return a1;
}

int  ShowControlsAndCloseDialogs(int a1)
{
  *(u8 *)(a1 + 88) &= ~0x80u;
  SetControlVisibility(a1 + 11040, 1);
  SetControlVisibility(a1 + 9504, 1);
  JumpObjectMotionForward(a1 + 10304);
  return JumpObjectMotionForward(a1 + 10672);
}

int  PlaySpritePressSound(int result, int a2, short a3)
{
  int v3;

  v3 = *(short *)(*(u32 *)(a2 + 4) + 20);
  if ( v3 != -1 )
    return PlaySoundEffect(result + 288, (short)(v3 + a3));
  return result;
}
