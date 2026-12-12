/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTilemapCell main_020094f0_usa_cache_types
#define GetTilemapCellAddress target_020099ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Data_SetTilemapCell_arg0 {
    u8 padding_0[14];
    u16 field_e;
};
struct Data_GetTilemapCellAddress_arg0 {
    u8 padding_0[10];
    u16 field_a;
};
u16 * GetTilemapCellAddress(struct Data_GetTilemapCellAddress_arg0 *, u32, s32);

void SetTilemapCell(struct Data_SetTilemapCell_arg0 *arg0, u16 arg1, s32 arg2, s32 arg3)
{
  u16 *temp_r0;
  s32 var_r1;
  temp_r0 = GetTilemapCellAddress((struct Data_GetTilemapCellAddress_arg0 *) arg0, (u32) arg1, arg2);
  if (arg0->field_e == 1)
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
      *temp_r0 = (u16) arg3;
      return;

    case 1:
      *((unsigned char *)(temp_r0)) = arg3;
      return;

  }

}
