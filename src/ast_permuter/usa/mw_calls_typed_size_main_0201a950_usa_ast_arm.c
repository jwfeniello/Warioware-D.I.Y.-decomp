/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeChannelBuffers_0201a950 main_0201a950_usa_ast
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define CallChannelFreeCallback target_0201e2ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 *target_021a2b34;
void FreeChannelPtrIfSet_0201a9a0(s32 *, void *);
void FreeChannelPtrIfSet_0201a9c4(s32 *, void *);
void CallChannelFreeCallback(void *, s32);

void FreeChannelBuffers_0201a950(void *arg0)
{
  s32 *new_var;
  s32 temp_r1;
  new_var = target_021a2b34;
  temp_r1 = *((s32 *) (((u8 *) arg0) + 0x14));
  if (temp_r1 != 0)
  {
    CallChannelFreeCallback(new_var, temp_r1);
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
  }
  FreeChannelPtrIfSet_0201a9c4(target_021a2b34, arg0 + 0x10);
  FreeChannelPtrIfSet_0201a9a0(target_021a2b34, arg0 + 0xC);
}

