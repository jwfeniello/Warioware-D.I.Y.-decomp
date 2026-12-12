/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartScreenFadeOnce main_02005f30_usa_ast
#define PlaySoundById target_0208e930_a2
#define NNS_SndPlayerSetVolume target_0208c368_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
struct Data_StartScreenFadeOnce_arg0 {
    u8 padding_0[872658];
    u8 field_d50d2;
    u8 padding_d50d3[1];
    u32 field_d50d4;
};
extern s32 PlaySoundById(s32, s32);
extern u8 target_0219f010[];
extern void NNS_SndPlayerSetVolume(void *, s32);

void StartScreenFadeOnce(struct Data_StartScreenFadeOnce_arg0 *arg0, int arg1)
{
  u8 *new_var;
  if (arg0->field_d50d2 != '\0')
  {
    return;
  }
  new_var = arg0[1].padding_0 + 8;
  if ((*((u8 *) (target_0219f010 + 0xd0))) != '\0')
  {
    PlaySoundById((int) new_var, arg1);
  }
  NNS_SndPlayerSetVolume(arg0[1].padding_0 + 8, arg0->field_d50d4);
  arg0->field_d50d2 = '\x01';
  return;
}

