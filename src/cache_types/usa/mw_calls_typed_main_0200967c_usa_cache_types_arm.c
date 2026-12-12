/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTilemapCell main_0200967c_usa_cache_types
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Data_GetTilemapCell_arg0 {
    u8 padding_0[10];
    u16 field_a;
};
struct Data_GetTilemapCellAddress_arg0 {
    u8 padding_0[10];
    u16 field_a;
};
u16 * GetTilemapCellAddress(struct Data_GetTilemapCellAddress_arg0 *, u32, s32);

s32 GetTilemapCell(struct Data_GetTilemapCell_arg0 *arg0, u32 arg1, u32 arg2)
{
  s32 var_r1;
  u16 *temp_r0;
  u16 var_r2;
  if (arg1 >= ((u32) arg0->field_a))
  {
    return 0;
  }
  if (arg2 >= ((u32) (*((u16 *) (((u8 *) arg0) + 0xC)))))
  {
    return 0;
  }
  temp_r0 = GetTilemapCellAddress((struct Data_GetTilemapCellAddress_arg0 *) arg0, arg1, (s32) arg2);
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
