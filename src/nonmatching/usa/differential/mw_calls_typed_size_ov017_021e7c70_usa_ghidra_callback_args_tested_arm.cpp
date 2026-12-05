/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct Data_func_0200c034_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_0200c05c_arg0 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_0200c084_arg0 {
    u32 field_0;
    u32 field_4;
};
struct Data_func_0200c3cc_result {
    u8 padding_0[1];
    s8 field_1;
    s8 field_2;
};
struct Data_func_02038a28_arg0 {
    u8 padding_0[304];
    u16 field_130;
    u16 field_132;
    u16 field_134;
    u16 field_136;
    u16 field_138;
    u16 field_13a;
    u16 field_13c;
    u16 field_13e;
    u32 field_140;
    u32 field_144;
    u16 field_148;
    u8 padding_14a[2];
    u32 field_14c;
    u32 field_150;
    u8 padding_154[12];
    u32 field_160;
    u32 field_164;
    u32 field_168;
    u32 field_16c;
    u32 field_170;
    u32 field_174;
    u32 field_178;
    u32 field_17c;
    u32 field_180;
    u32 field_184;
    u32 field_188;
    u32 field_18c;
    u32 field_190;
    s16 field_194;
    u16 field_196;
    u8 field_198;
    u8 padding_199[15];
    u32 field_1a8;
    u8 padding_1ac[76];
    u32 field_1f8;
    u32 field_1fc;
    u8 padding_200[884];
    u8 field_574;
    u8 padding_575[367];
    u8 field_6e4;
    u8 padding_6e5[367];
    u8 field_854;
};
struct Data_func_ov017_021f1dd4_arg0_field23b4 {
    u8 padding_0[4];
    u32 field_4;
};
struct Data_func_ov017_021f1dd4_arg0_field3818 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_ov017_021f1dd4_arg0 {
    u8 padding_0[3624];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[104];
    u32 field_eb8;
    u32 field_ebc;
    u8 padding_ec0[8];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5348];
    struct Data_func_ov017_021f1dd4_arg0_field23b4 * field_23b4;
    u8 padding_23b8[16];
    u32 field_23c8;
    u32 field_23cc;
    u32 field_23d0;
    u32 field_23d4;
    u32 field_23d8;
    u32 field_23dc;
    u32 field_23e0;
    u8 field_23e4;
    u8 field_23e5;
    u8 padding_23e6[5170];
    struct Data_func_ov017_021f1dd4_arg0_field3818 * field_3818;
    u8 padding_381c[8776];
    u8 field_5a64;
    u8 padding_5a65[371];
    u8 field_5bd8;
    u8 padding_5bd9[15387];
    u8 field_97f4;
    u8 padding_97f5[367];
    u8 field_9964;
    u8 padding_9965[367];
    u8 field_9ad4;
    u8 padding_9ad5[367];
    u8 field_9c44;
    u8 padding_9c45[367];
    u8 field_9db4;
    u8 padding_9db5[5519];
    u8 field_b344;
    u8 padding_b345[183];
    u32 field_b3fc;
    u8 padding_b400[12];
    u32 field_b40c;
    u8 padding_b410[72];
    s16 field_b458;
    u8 padding_b45a[15058];
    u32 field_ef2c;
    u8 padding_ef30[76];
    u32 field_ef7c;
    u32 field_ef80;
    u8 padding_ef84[8584];
    u32 field_1110c;
    u8 padding_11110[48256];
    u32 field_1cd90;
    u32 field_1cd94;
    u8 padding_1cd98[4];
    u8 field_1cd9c;
    u8 padding_1cd9d[1];
    u8 field_1cd9e;
    u8 field_1cd9f;
    u8 padding_1cda0[2];
    u8 field_1cda2;
    u8 padding_1cda3[1];
    u8 field_1cda4;
    u8 padding_1cda5[3];
    u8 field_1cda8;
    u8 field_1cda9;
    u8 padding_1cdaa[1];
    u8 field_1cdab;
    u8 padding_1cdac[3988];
    u32 field_1dd40;
    u8 padding_1dd44[92];
    s32 field_1dda0;
    s32 field_1dda4;
    s32 field_1dda8;
    s32 field_1ddac;
    u8 padding_1ddb0[28];
    u32 field_1ddcc;
    u32 field_1ddd0;
};
struct Data_func_ov017_021f4ea4_arg0_field1cb94 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov017_021f4ea4_arg0_field1cd04 {
    u16 field_0;
    u8 padding_2[2];
    u32 field_4;
};
struct Data_func_ov017_021f4ea4_arg0 {
    u8 padding_0[148];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[3468];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[12];
    u32 field_e5c;
    u8 padding_e60[104];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[7324];
    u32 field_2b6c;
    u8 field_2b70;
    u8 padding_2b71[3];
    u32 field_2b74;
    u8 field_2b78;
    u8 padding_2b79[233];
    s16 field_2c62;
    u8 padding_2c64[29704];
    u32 field_a06c;
    u8 padding_a070[220];
    u32 field_a14c;
    u8 padding_a150[12];
    u32 field_a15c;
    u8 padding_a160[72];
    s16 field_a1a8;
    u8 padding_a1aa[44];
    s16 field_a1d6;
    u8 padding_a1d8[4];
    u32 field_a1dc;
    u8 padding_a1e0[220];
    u32 field_a2bc;
    u8 padding_a2c0[12];
    u32 field_a2cc;
    u8 padding_a2d0[72];
    s16 field_a318;
    u8 padding_a31a[44];
    s16 field_a346;
    u8 padding_a348[4];
    u32 field_a34c;
    u8 padding_a350[220];
    u32 field_a42c;
    u8 padding_a430[12];
    u32 field_a43c;
    u8 padding_a440[72];
    s16 field_a488;
    u8 padding_a48a[44];
    s16 field_a4b6;
    u8 padding_a4b8[4];
    u32 field_a4bc;
    u8 padding_a4c0[220];
    u32 field_a59c;
    u8 padding_a5a0[12];
    u32 field_a5ac;
    u8 padding_a5b0[72];
    s16 field_a5f8;
    u8 padding_a5fa[44];
    s16 field_a626;
    u8 padding_a628[3356];
    u8 field_b344;
    u8 padding_b345[183];
    u32 field_b3fc;
    u8 padding_b400[12];
    u32 field_b40c;
    u8 padding_b410[72];
    s16 field_b458;
    u8 padding_b45a[71482];
    struct Data_func_ov017_021f4ea4_arg0_field1cb94 * field_1cb94;
    u8 padding_1cb98[12];
    u32 field_1cba4;
    u8 padding_1cba8[72];
    s16 field_1cbf0;
    u8 padding_1cbf2[274];
    struct Data_func_ov017_021f4ea4_arg0_field1cd04 * field_1cd04;
    u8 padding_1cd08[12];
    u32 field_1cd14;
    u8 padding_1cd18[72];
    s16 field_1cd60;
    u8 padding_1cd62[61];
    u8 field_1cd9f;
    u8 padding_1cda0[1];
    u8 field_1cda1;
    u8 field_1cda2;
    u8 padding_1cda3[1];
    u8 field_1cda4;
    u8 padding_1cda5[3995];
    u32 field_1dd40;
};
struct Data_func_ov017_021e7c70_arg0_field3818 {
    u8 padding_0[16];
    u32 field_10;
};
struct Data_func_ov017_021e7c70_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[59];
    u32 field_94;
    u32 field_98;
    u8 padding_9c[3468];
    u16 field_e28;
    s16 field_e2a;
    u8 padding_e2c[34];
    u16 field_e4e;
    u8 padding_e50[120];
    u32 field_ec8;
    u32 field_ecc;
    u8 padding_ed0[5376];
    u32 field_23d0;
    u32 field_23d4;
    u8 padding_23d8[1944];
    u8 field_2b70;
    u8 padding_2b71[7];
    u8 field_2b78;
    u8 padding_2b79[233];
    s16 field_2c62;
    u8 padding_2c64[2996];
    struct Data_func_ov017_021e7c70_arg0_field3818 * field_3818;
    u8 padding_381c[8776];
    u8 field_5a64;
    u8 padding_5a65[371];
    u8 field_5bd8;
    u8 padding_5bd9[15387];
    u8 field_97f4;
    u8 padding_97f5[367];
    u8 field_9964;
    u8 padding_9965[367];
    u8 field_9ad4;
    u8 padding_9ad5[367];
    u8 field_9c44;
    u8 padding_9c45[367];
    u8 field_9db4;
    u8 padding_9db5[695];
    u32 field_a06c;
    u8 padding_a070[358];
    s16 field_a1d6;
    u8 padding_a1d8[4];
    u32 field_a1dc;
    u8 padding_a1e0[358];
    s16 field_a346;
    u8 padding_a348[4];
    u32 field_a34c;
    u8 padding_a350[358];
    s16 field_a4b6;
    u8 padding_a4b8[4];
    u32 field_a4bc;
    u8 padding_a4c0[358];
    s16 field_a626;
    u8 padding_a628[3356];
    u8 field_b344;
    u8 padding_b345[2791];
    u8 field_be2c;
    u8 padding_be2d[367];
    u8 field_bf9c;
    u8 padding_bf9d[10367];
    u8 field_e81c;
    u8 padding_e81d[367];
    u8 field_e98c;
    u8 padding_e98d[54607];
    u32 field_1bedc;
    u32 field_1bee0;
    u8 padding_1bee4[3248];
    u32 field_1cb94;
    u8 padding_1cb98[12];
    u32 field_1cba4;
    u8 padding_1cba8[72];
    s16 field_1cbf0;
    u8 padding_1cbf2[274];
    u32 field_1cd04;
    u8 padding_1cd08[12];
    u32 field_1cd14;
    u8 padding_1cd18[72];
    s16 field_1cd60;
    u8 padding_1cd62[50];
    u32 field_1cd94;
    u8 padding_1cd98[6];
    u8 field_1cd9e;
    u8 field_1cd9f;
    u8 padding_1cda0[1];
    u8 field_1cda1;
    u8 field_1cda2;
    u8 padding_1cda3[1];
    u8 field_1cda4;
    u8 padding_1cda5[6];
    u8 field_1cdab;
    u8 padding_1cdac[35];
    u8 field_1cdcf;
    u8 padding_1cdd0[3952];
    u32 field_1dd40;
    u8 padding_1dd44[92];
    s32 field_1dda0;
    s32 field_1dda4;
    s32 field_1dda8;
    s32 field_1ddac;
    u8 padding_1ddb0[28];
    u32 field_1ddcc;
    u32 field_1ddd0;
};
struct Data_func_ov017_021eca38_arg0 {
    u8 padding_0[11180];
    u8 field_2bac;
    u8 padding_2bad[3951];
    u8 field_3b1c;
    u8 padding_3b1d[3579];
    u8 field_4918;
    u8 padding_4919[2091];
    u8 field_5144;
    u8 padding_5145[2091];
    u8 field_5970;
    u8 padding_5971[975];
    u8 field_5d40;
    u8 padding_5d41[2091];
    u8 field_656c;
    u8 padding_656d[5807];
    u8 field_7c1c;
    u8 padding_7c1d[4691];
    u8 field_8e70;
    u8 padding_8e71[11991];
    u8 field_bd48;
    u8 padding_bd49[64583];
    u8 field_1b990;
    u8 padding_1b991[5131];
    u8 field_1cd9c;
    u8 padding_1cd9d[8];
    u8 field_1cda5;
    u8 field_1cda6;
    u8 padding_1cda7[4061];
    s32 field_1dd84;
};
struct Data_func_ov017_021ecac0_arg0 {
    u8 padding_0[88];
    u8 field_58;
    u8 padding_59[11031];
    u8 field_2b70;
    u8 padding_2b71[7];
    u8 field_2b78;
    u8 padding_2b79[7];
    u8 field_2b80;
    u8 padding_2b81[37547];
    u8 field_be2c;
    u8 padding_be2d[367];
    u8 field_bf9c;
    u8 padding_bf9d[10367];
    u8 field_e81c;
    u8 padding_e81d[367];
    u8 field_e98c;
    u8 padding_e98d[54439];
    u32 field_1be34;
    u8 padding_1be38[164];
    u32 field_1bedc;
    u32 field_1bee0;
    u8 padding_1bee4[16];
    u32 field_1bef4;
    u32 field_1bef8;
    u32 field_1befc;
    u8 field_1bf00;
};
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" s32 target_02031018(...);
extern "C" s32 target_021f4ea4(...);
extern "C" s8 * target_0200c084(...);
extern "C" struct Data_func_0200c3cc_result * target_0200c3cc(...);
extern "C" u32 target_0200c250(...);
extern "C" u8 target_021a2760[];
extern "C" u8 target_021a2bcc[];
extern "C" u8 target_021a2c24[];
extern "C" u8 target_021a2c88[];
extern "C" u8 target_021a2c8c[];
extern "C" u8 target_021a2c94[];
extern "C" u8 target_021cad24[];
extern "C" u8 target_02202600[];
extern "C" void * target_0200c05c(...);
extern "C" void target_0200c034(...);
extern "C" void target_02037bd4(...);
extern "C" void target_02038a28(...);
extern "C" void target_02038a28_a772971905(...);
extern "C" void target_021eca38(...);
extern "C" void target_021ecac0(...);
extern "C" void target_021f1dd4(...);

extern "C" void ov017_021e7c70_usa_ghidra_callback_args(struct Data_func_ov017_021e7c70_arg0 *arg0,uint *arg1)

{
  int arg4;
  int arg6;
  int iVar1;
  struct Data_func_0200c3cc_result *pDVar2;
  uint arg2;
  int iVar3;
  int iVar4;
  int iVar5;
  struct Data_func_0200c034_arg0 aDStack_58 [9];
  
  iVar1 = target_021f4ea4((struct Data_func_ov017_021f4ea4_arg0 *)arg0);
  if (iVar1 != 0) {
    return;
  }
  target_02037bd4((int)arg0,arg1,arg0->field_1cdcf,1,0);
  target_021f1dd4((struct Data_func_ov017_021f1dd4_arg0 *)arg0);
  target_021f4ea4((struct Data_func_ov017_021f4ea4_arg0 *)arg0);
  arg0->field_1cd94 = 0;
  arg6 = (*(s32 *)(target_02202600+0x4a0));
  arg4 = (*(s32 *)(target_02202600+0x268));
  iVar4 = (*(s32 *)(target_02202600+0x260));
  iVar5 = (*(s32 *)(target_02202600+0x258));
  iVar3 = (*(s32 *)(target_02202600+0x250));
  iVar1 = (*(s32 *)(target_02202600+0x238));
  if ((*(s32 *)target_021a2c24) == 1) {
    target_021ecac0((struct Data_func_ov017_021ecac0_arg0 *)arg0);
    return;
  }
  switch((*(u32 *)target_021a2c94)) {
  case 0:
    iVar3 = (*(s32 *)(target_02202600+0x264)) + -0x70;
    iVar1 = (*(s32 *)(target_02202600+0x26c)) + -0x70;
    pDVar2 = target_0200c3cc((int *)((u32)target_021a2760),0xe0014);
    target_02038a28_a772971905((struct Data_func_02038a28_arg0 *)arg0, arg0->padding_23d8 + 0x728, (int)pDVar2, 0x200, arg4, iVar1, iVar4, iVar3, static_cast<Callback>(0));
    target_021eca38((struct Data_func_ov017_021eca38_arg0 *)arg0);
    break;
  case 1:
    target_0200c034(aDStack_58);
    arg2 = target_02031018((*(s32 *)(target_021cad24+0xb2c)),(*(s32 *)target_021a2bcc),(*(s32 *)target_021a2c8c));
    target_0200c250((uint)aDStack_58,3,arg2);
    pDVar2 = target_0200c3cc((int *)((u32)target_021a2760),0xe001a);
    target_0200c084((struct Data_func_0200c084_arg0 *)aDStack_58,(schar *)pDVar2);
    target_02038a28_a772971905((struct Data_func_02038a28_arg0 *)arg0, arg0->padding_23d8 + 0x728, aDStack_58[0].field_4, 0x200, (*(s32 *)(target_02202600+0x4c8)), (*(s32 *)(target_02202600+0x4cc)) + -0x70, (*(s32 *)(target_02202600+0x4b8)), (*(s32 *)(target_02202600+0x4bc)) + -0x70, static_cast<Callback>(0));
    target_021eca38((struct Data_func_ov017_021eca38_arg0 *)arg0);
    target_0200c05c((struct Data_func_0200c05c_arg0 *)aDStack_58);
    break;
  case 2:
    iVar5 = (*(s32 *)(target_02202600+0x4a4)) + -0x70;
    iVar3 = (*(s32 *)(target_02202600+0x23c)) + -0x70;
    pDVar2 = target_0200c3cc((int *)((u32)target_021a2760),(*(s32 *)target_021a2c88) + 0xe0016);
    target_02038a28((struct Data_func_02038a28_arg0 *)arg0,arg0->padding_23d8 + 0x728,(int)pDVar2,0x200,iVar1
                  ,iVar3,arg6,iVar5,0,0);
    target_021eca38((struct Data_func_ov017_021eca38_arg0 *)arg0);
    break;
  case 3:
    goto code_r0x021e7d98;
  case 4:
    goto code_r0x021e7d98;
  case 5:
code_r0x021e7d98:
    iVar4 = (*(s32 *)(target_02202600+0x254)) + -0x70;
    iVar1 = (*(s32 *)(target_02202600+0x25c)) + -0x70;
    pDVar2 = target_0200c3cc((int *)((u32)target_021a2760),0xe0015);
    target_02038a28_a772971905((struct Data_func_02038a28_arg0 *)arg0, arg0->padding_23d8 + 0x728, (int)pDVar2, 0x200, iVar5, iVar1, iVar3, iVar4, static_cast<Callback>(0));
    target_021eca38((struct Data_func_ov017_021eca38_arg0 *)arg0);
  }
  return;
}

