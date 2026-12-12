
typedef int s32;
typedef unsigned char u8;

extern void *target_0225585c;
s32  target_02245e6c_a1(s32);
void  target_022471f0_a3(s32, s32, s32);
void target_02245f6c(void);
void target_02245f80(void);

s32 ov030_02246bd0_usa_ast(s32 arg0)
{
  u8 *new_var;
  s32 var_r5;
  var_r5 = 0;
  target_02245f6c();
  new_var = ((u8 *) target_0225585c) + 0xC;
  if (target_0225585c != 0)
  {
    if (((*((s32 *) (((u8 *) target_0225585c) + 8))) == arg0) && ((*((s32 *) (((u8 *) (*((void **) new_var))) + 4))) == 0))
    {
      *((s32 *) (((u8 *) (*((void **) (((u8 *) target_0225585c) + 0xC)))) + 4)) = 1;
      target_022471f0_a3((s32) (*((void **) (((u8 *) target_0225585c) + 0xC))), *((s32 *) (((u8 *) target_0225585c) + 0x10)), 1);
      var_r5 = 1;
    }
  }
  if (var_r5 == 0)
  {
    var_r5 = target_02245e6c_a1(arg0);
  }
  target_02245f80();
  return var_r5;
}

