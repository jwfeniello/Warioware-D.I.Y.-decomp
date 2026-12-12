/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleCreationSceneModeRequest ov012_021e6e4c_usa_ast
#define RequestSceneMode target_02002298
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

struct Data_RequestSceneMode_arg0 {
    u8 padding_0[112];
    u32 field_70;
    u8 padding_74[45];
    u8 field_a1;
    u8 padding_a2[3];
    u8 field_a5;
};
struct Data_func_ov012_021e6e4c_arg0 {
    u8 padding_0[16];
    u32 field_10;
};
extern M2C_UNK target_0219f010;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2c60;
extern s32 target_021a2ca8;
extern s32 target_021a2cb0;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
void RequestSceneMode(struct Data_RequestSceneMode_arg0 *, s32);

void HandleCreationSceneModeRequest(struct Data_func_ov012_021e6e4c_arg0 *arg0)
{
  s32 var_r4;
  RequestSceneMode((struct Data_RequestSceneMode_arg0 *) arg0->field_10, 4);
  var_r4 = 2;
  target_021a2b94 = 0;
  target_021a2c60 = 2;
  target_020c0b55 = 0;
  target_021a2b67 = 0;
  switch (target_021a2cb0)
  {
    case 0:
      target_021a2b68 = (target_020c0b56 = 0);
      if (target_021a2ca8 == 0)
    {
      var_r4 = 1;
    }
      target_021a2b98 = var_r4;
      break;

    case 1:
      target_020c0b56 = 1;
      target_021a2b68 = 1;
      target_021a2b98 = 3;
      break;

  }

  *((s8 *) (((u8 *) (&target_0219f010)) + 0xD3)) = 0;
}

