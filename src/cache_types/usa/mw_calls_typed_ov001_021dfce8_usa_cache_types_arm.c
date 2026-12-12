/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowBackgroundMessageForSelection ov001_021dfce8_usa_cache_types
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationCallback target_0200ee5c
#define gNoCallback target_020bfc00
#define DrawBackgroundMessage target_021dfd54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetAnimationCallback();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_021e035c;
extern s32 target_021a2b88;
void DrawBackgroundMessage();

void ShowBackgroundMessageForSelection(void *arg0)
{
  s32 var_r5;
  if ((*((s32 *) (((u8 *) arg0) + 0x4498))) == (-1))
  {
    var_r5 = target_021a2b88;
  }
  else
  {
    var_r5 = *((s32 *) (((u8 *) arg0) + 0x449C));
  }
  SetAnimationCallback(((void *) arg0) + 0x3F2C, 1, *((const Copy2 *) (((u8 *) (&gNoCallback)) + 0x0)));
  SetSpriteAnimationIndex(((void *) arg0) + 0x3FF4, *((short *)(((unsigned char *)(&target_021e035c)) + (var_r5 * 2))));
  DrawBackgroundMessage(arg0);
}
