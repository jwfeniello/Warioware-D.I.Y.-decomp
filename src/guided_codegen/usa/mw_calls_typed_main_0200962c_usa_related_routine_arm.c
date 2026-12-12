/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBitmapPixel main_0200962c_usa_related_routine
#define GetBitmapRowAddress target_020094d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Data_func_0200967c_arg0 {
    u8 padding_0[10];
    u16 field_a;
};

extern u16 *GetBitmapRowAddress(void *, u32);

s32 GetBitmapPixel(struct Data_func_0200967c_arg0 *arg0, u32 arg1 )
{
  s32 var_r1;
  u16 *temp_r0;
  u16 var_r2;
  if (arg1 >= ((u32) (*((u16 *) ((u8 *)arg0+8)))))
  {
    return 0;
  }
  temp_r0 = GetBitmapRowAddress(arg0,arg1);
  var_r2 = 0;
  if ((*((u16 *) (((u8 *) arg0) + 0xE))) == 1)
  {
    var_r1 = 1;
  }
  else
  {
    var_r1 = 2;
  }
  switch (var_r1)
  {
    case 2:
      var_r2 = *temp_r0;
      break;

    case 1:
      var_r2 = *((unsigned char *)(temp_r0));
      break;

  }

  return (s32) var_r2;
}
