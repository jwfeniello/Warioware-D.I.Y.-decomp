/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCanvasSurface itcm_01ff82f0_usa_ast
#define AllocWithFlags target_02002730
#define ReleaseImageBuffer target_01ff8364
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

u32 * AllocWithFlags();
void ReleaseImageBuffer();

void InitCanvasSurface(void *arg0, s32 arg1, u32 arg2)
{
  s32 var_ip;
  u32 temp_r0;
  ReleaseImageBuffer();
  *((s32 *) (((u8 *) arg0) + 0xC)) = arg1;
  *((u32 *) (((u8 *) arg0) + 0x10)) = arg2;
  if ((*((u16 *) (((u8 *) arg0) + 0x14))) == 0)
  {
    var_ip = 0x20;
  }
  else
  {
    var_ip = 0x40;
  }
  temp_r0 = (*((s32 *) (((u8 *) arg0) + 0xC))) * (*((u32 *) (((u8 *) arg0) + 0x10)));
  temp_r0 = temp_r0 * var_ip;
  *((u32 *) (((u8 *) arg0) + 8)) = temp_r0;
  *((u32 **) (((u8 *) arg0) + 4)) = AllocWithFlags(temp_r0, 0);
  *((s32 *) (((u8 *) arg0) + 0x18)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x20)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1C)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0xC))) * 8);
  *((s32 *) (((u8 *) arg0) + 0x24)) = (s32) ((*((u32 *) (((u8 *) arg0) + 0x10))) * 8);
}

