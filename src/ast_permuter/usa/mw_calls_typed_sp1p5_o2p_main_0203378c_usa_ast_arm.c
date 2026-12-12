/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneChildVisibility main_0203378c_usa_ast
#define SetControlVisibility target_0200ea20
#define SetWidgetListVisibility target_020116a4
#define UpdateScenePalettes target_02034480
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

extern M2C_UNK target_020c94f4;
void SetControlVisibility(void *, s32);
void SetWidgetListVisibility(void *, s32);
void UpdateScenePalettes(void *);

void SetSceneChildVisibility(s32 arg0)
{
  s32 temp_r1;
  s32 temp_r2;
  s32 var_r3;
  s32 var_r3_2;
  void *temp_r0;
  void *temp_r1_2;
  void *temp_r2_2;
  var_r3 = 0;
  do
  {
    temp_r1 = (var_r3 * 0x118) + arg0;
    *((s16 *) (((u8 *) temp_r1) + 0xF0)) = (s16) (*((s32 *) (((u8 *) arg0) + 0x14)));
    var_r3 += 1;
  }
  while (var_r3 < 0xF);
  var_r3_2 = 0;
  *((s32 *) (((u8 *) arg0) + 0x10D8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x10DC)) = 0;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0xB4)) = 0;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0xCC)) = 0;
  do
  {
    temp_r2 = (var_r3_2 * 0x118) + arg0;
    var_r3_2 += 1;
    *((s16 *) (((u8 *) temp_r2) + 0x50)) = 0;
  }
  while (var_r3_2 < 0xF);
  temp_r0 = *((void **) (((u8 *) arg0) + 0x10E0));
  if (temp_r0 != 0)
  {
    SetControlVisibility(temp_r0, 0);
    SetWidgetListVisibility(*((void **) (((u8 *) arg0) + 0x10E0)), 0);
    temp_r2_2 = *((void **) (((u8 *) arg0) + 0x10E0));
    *((u8 *) (((u8 *) temp_r2_2) + 0x20)) = (u8) ((*((u8 *) (((u8 *) temp_r2_2) + 0x20))) | 0x80);
    temp_r1_2 = *((void **) (((u8 *) arg0) + 0x10E0));
    *((u8 *) (((u8 *) temp_r1_2) + 0x20)) = (u8) ((*((u8 *) (((u8 *) temp_r1_2) + 0x20))) & (~0x20));
  }
  *((s8 *) (((u8 *) arg0) + 0x10E4)) = 0;
  UpdateScenePalettes((void *) arg0);
}

