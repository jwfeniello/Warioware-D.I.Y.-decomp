/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideOffscreenSoundWidgets ov018_021e9538_usa_ast
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

void SetControlVisibility(void *, s32);

void HideOffscreenSoundWidgets(s32 arg0)
{
  s32 temp_r0;
  s32 temp_r2;
  s32 var_r6;
  s32 var_r7;
  var_r6 = 0;
  do
  {
    temp_r0 = var_r6 * 0x4A4;
    var_r7 = 0;
    loop_2:
    ;

    if (((s32) (*((s32 *) (((u8 *) ((arg0 + temp_r0) + (var_r7 * 0x18C))) + 0x22360)))) <= (-0x20000))
    {
      SetControlVisibility(((((u8 *) arg0) + 0x221EC) + temp_r0) + (var_r7 * 0x18C), 0);
    }
    var_r7 += 1;
    if (var_r7 < 3)
    {
      goto loop_2;
    }
    var_r6 += 1;
  }
  while (var_r6 < 2);
}

