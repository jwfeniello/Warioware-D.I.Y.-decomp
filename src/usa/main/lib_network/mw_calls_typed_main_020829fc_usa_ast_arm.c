/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPSi_SslWrite2 main_020829fc_usa_ast
#define MemCopyAsm target_020956d8
#define make_ciphertext target_020817bc
#define CPSi_TcpWrite2Raw target_0207e57c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

M2C_UNK MemCopyAsm();
extern M2C_UNK (*target_021cdb84)(u8 *);
extern s32 make_ciphertext();
extern u8 *(*target_021cdb58)(u32);
u32 CPSi_TcpWrite2Raw();

s32 CPSi_SslWrite2(u8 *arg0, u32 arg1, u8 *arg2, s32 arg3, void *arg4)
{
  u8 *sp8;
  s32 sp4;
  u8 *temp_r0;
  s32 var_r5;
  s32 var_r6;
  s32 var_r7;
  u32 temp_r0_2;
  u32 temp_r11;
  u32 var_r9;
  u8 *var_r10;
  u8 *var_r8;
  var_r9 = arg1;
  var_r10 = arg0;
  sp8 = *((u8 **) (((u8 *) arg4) + 0xC));
  var_r8 = arg2;
  var_r5 = var_r9 + arg3;
  sp4 = 0;
  loop_1:
  if (var_r5 > 0xB4F)
  {
    var_r6 = 0xB4F;
  }
  else
  {
    var_r6 = var_r5;
  }

  temp_r0 = target_021cdb58(var_r6 + 0x19);
  if (temp_r0 != 0)
  {
    if (var_r9 >= ((u32) var_r6))
    {
      var_r7 = var_r6;
    }
    else
    {
      var_r7 = (s32) var_r9;
    }
    temp_r11 = var_r6 - var_r7;
    MemCopyAsm(var_r10, temp_r0 + 5, (u32) var_r7);
    var_r10 = &var_r10[var_r7];
    var_r9 -= var_r7;
    MemCopyAsm(var_r8, &(temp_r0 + 5)[var_r7], temp_r11);
    *((u8 *) (((u8 *) temp_r0) + 0)) = 0x17;
    *((s8 *) (((u8 *) temp_r0) + 1)) = 3;
    *((s8 *) (((u8 *) temp_r0) + 2)) = 0;
    *((s8 *) (((u8 *) temp_r0) + 3)) = (s8) (var_r6 >> 8);
    var_r8 = &var_r8[temp_r11];
    *((s8 *) (((u8 *) temp_r0) + 4)) = (s8) var_r6;
    temp_r0_2 = make_ciphertext(sp8, temp_r0);
    if (CPSi_TcpWrite2Raw(temp_r0, temp_r0_2, 0, 0, arg4) < temp_r0_2)
    {
      var_r6 = 0;
    }
    target_021cdb84(temp_r0);
    var_r5 -= var_r6;
    sp4 += var_r6;
    if ((var_r5 != 0) && (var_r6 != 0))
    {
      goto loop_1;
    }
  }
  return sp4;
}

