
typedef int s32;
typedef signed char s8;

s32 ov030_02248f04_usa_ast(s8 *arg0, s8 *arg1, s32 arg2)
{
  s32 var_lr;
  s32 var_r4;
  s8 *var_r0;
  s8 *var_r1;
  s8 temp_ip;
  var_r0 = arg0;
  var_r1 = arg1;
  var_r4 = 0;
  var_lr = 0;
  if (arg2 > 0)
  {
    do
    {
      temp_ip = *var_r1;
      if (!(temp_ip == 0))
      {
        var_r4 += 1;
        var_r1 += 1;
        *var_r0 = temp_ip;
        var_r0 += 1;
      }
      else
      {
        *var_r0 = 0;
        var_r0 += 1;
      }
      var_lr = var_lr + 1;
    }
    while (var_lr < arg2);
  }
  return var_r4;
}

