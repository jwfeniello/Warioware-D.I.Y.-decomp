/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocTilemapBuffer main_02008cb4_usa_ast
#define AllocWithFlags target_02002730
#define ReleaseTileBuffer target_02008dec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

u32 * AllocWithFlags();
void ReleaseTileBuffer();

void AllocTilemapBuffer(void *arg0, u16 arg1, u16 arg2)
{
  int new_var;
  s32 var_r3;
  ReleaseTileBuffer();
  *((u16 *) (((u8 *) arg0) + 0xA)) = arg1;
  *((u16 *) (((u8 *) arg0) + 0xC)) = arg2;
  if ((*((u16 *) (((u8 *) arg0) + 0xE))) == 1)
  {
    var_r3 = 1;
  }
  else
  {
    var_r3 = 2;
  }
  new_var = (*((u16 *) (((u8 *) arg0) + 0xA))) * (*((u16 *) (((u8 *) arg0) + 0xC)));
  *((u16 *) (((u8 *) arg0) + 8)) = (u16) (new_var * var_r3);
  *((u32 **) (((u8 *) arg0) + 4)) = AllocWithFlags((u32) (*((u16 *) (((u8 *) arg0) + 8))), 0);
}

