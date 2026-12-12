/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSampleRingBuffer main_02017e8c_usa_ast
#define PushRingBufferByte target_02017ef0
#define EstimateMode target_020180a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

u8 EstimateMode();
void PushRingBufferByte();

void AdvanceSampleRingBuffer(void *arg0)
{
  u8 *new_var;
  u8 temp_r0;
  s8 temp_r0_2;
  PushRingBufferByte(arg0 + 0xC);
  temp_r0 = EstimateMode(arg0, 8U);
  PushRingBufferByte(arg0 + 0x34, temp_r0);
  *((s32 *) (((u8 *) arg0) + 4)) = (s32) ((*((s32 *) (((u8 *) arg0) + 4))) + 1);
  new_var = (u8 *) arg0;
  ;
  if (temp_r0 == 0)
  {
    *((u8 *) (((u8 *) arg0) + 8)) = (u8) (((*((u8 *) (((u8 *) arg0) + 8))) & (~1)) | 1);
    return;
  }
  if ((((u32) ((*((u8 *) (new_var + 8))) << 0x1F)) >> 0x1F) != 0)
  {
    *((u8 *) (((u8 *) arg0) + 8)) = (u8) ((*((u8 *) (((u8 *) arg0) + 8))) | 2);
  }
}

