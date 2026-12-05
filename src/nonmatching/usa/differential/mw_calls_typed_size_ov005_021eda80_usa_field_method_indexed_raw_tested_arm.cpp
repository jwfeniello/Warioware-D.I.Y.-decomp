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
extern "C" s32 target_0220247c(...);
extern "C" s32 target_02202ae0(...);
extern "C" s8 * target_0200c084(...);
extern "C" s8 * target_0200c3cc(...);
extern "C" u8 target_021a2760[];
extern "C" u8 target_021a2b84[];
extern "C" u8 target_021a2b90[];
extern "C" u8 target_021a2bb8[];
extern "C" u8 target_021a2bc8[];
extern "C" u8 target_021a2bd8[];
extern "C" u8 target_022082b0[];
extern "C" u8 target_02208450[];
extern "C" void * target_021ed528(...);
extern "C" void target_01ff87cc(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200c250(...);
extern "C" void target_0200ea20(...);
extern "C" void target_0203d36c(...);
extern "C" void target_0209d000(...);
extern "C" void target_020ab05c(...);
extern "C" void target_02201974(...);

struct Object_0200ea20 {
    u8 storage[368];
    void method_0200ea20(s32);
};
struct GameArrays {
    u8 reserved_0[28276];
    Object_0200ea20 items_6e74[26];
};
extern "C" void ov005_021eda80_usa_field_method_indexed_raw(undefined *arg0,int arg1,int arg2)

{
    GameArrays *owner=(GameArrays *)arg0;
  uint arg2_00;
  undefined *puVar1;
  int iVar2;
  undefined *puVar3;
  short arg1_00;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined *puVar8;
  uint uStack_84;
  undefined auStack_74 [12];
  int iStack_68;
  int iStack_64;
  int iStack_60;
  undefined auStack_58 [15];
  undefined1 uStack_49;
  undefined auStack_48 [15];
  undefined1 uStack_39;
  undefined auStack_38 [15];
  undefined1 uStack_29;
  
  if (arg1 != 0) {
    (**(code **)(*(int *)(arg0 + 0x28c14) + 4))(arg0 + 0x28c00,0);
  }
  iVar5 = 0;
  do {
    iVar6 = 0;
    do {
      puVar1 = (unsigned char *)(target_021ed528(arg0,iVar5,iVar6));
      iVar2 = iVar6 * 3;
      iVar7 = iVar5 + iVar2;
      if (arg1 != 0) {
        iVar2 = *(int *)(puVar1 + 8);
      }
      uStack_84 = (uint)(arg1 != 0 && iVar2 != 0);
      owner->items_6e74[(iVar7 + 0xe)].method_0200ea20((s32)(arg1));
      puVar8 = arg0 + (iVar7 + 0x14) * 0x170 + 0x6e74;
      target_0200ea20(puVar8,uStack_84);
      puVar3 = puVar8 + 200;
      target_0200aa2c(puVar3,0x87);
      if (arg1 != 0) {
        puVar3 = (undefined *)arg2;
      }
      if (arg1 != 0 && puVar3 != (undefined *)0x0) {
        if ((*(s32 *)target_021a2bd8) == 0) {
          arg1_00 = 0x89;
        }
        else {
          arg1_00 = 0x8c;
        }
        target_0200aa2c(arg0 + (iVar7 + 0xe) * 0x170 + 0x6e74 + 200,arg1_00);
      }
      if (uStack_84 != 0) {
        uVar4 = (int)(*(int *)(puVar1 + 0xc) + 0xc7924c00U) >> 0x1f;
        arg2_00 = *(int *)(puVar1 + 0xc) + 0xc7924c00U;
        if ((int)uVar4 < 0) {
          uVar4 = 0;
          arg2_00 = uVar4;
        }
        target_0209d000((undefined *)&iStack_68,auStack_74,arg2_00,uVar4);
        target_020ab05c(auStack_38,0x10,(undefined *)((u32)target_02208450),iStack_68 + 2000);
        uStack_29 = 0;
        target_0200c250(arg0 + 0x28cc8,0,(int)auStack_38);
        target_020ab05c(auStack_48,0x10,(undefined *)((u32)target_02208450),iStack_64);
        uStack_39 = 0;
        target_0200c250(arg0 + 0x28cc8,1,(int)auStack_48);
        target_020ab05c(auStack_58,0x10,(undefined *)((u32)target_02208450),iStack_60);
        uStack_49 = 0;
        target_0200c250(arg0 + 0x28cc8,2,(int)auStack_58);
        puVar1 = (unsigned char *)(target_0200c3cc((undefined *)((u32)target_021a2760),0x7009a));
        target_0200c084(arg0 + 0x28cc8,puVar1);
        target_02201974(arg0,*(undefined **)(arg0 + 0x28ccc),(int)*(short *)(puVar8 + 0x14),
                            (int)*(short *)(puVar8 + 0x16),0x12,'\x01');
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 2);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 3);
  puVar1 = (undefined *)((u32)target_022082b0);
  if ((*(s32 *)target_021a2bd8) != 0) {
    puVar1 = (undefined *)(((*(s32 *)target_021a2b84) + (*(s32 *)target_021a2bc8) * 5) * 0x13 + (*(s32 *)target_021a2b90) + 0x2e4);
  }
  target_02201974(arg0,puVar1,(int)*(short *)(arg0 + 0x8138),(int)*(short *)(arg0 + 0x813a),10,
                      '\x01');
  target_01ff87cc(arg0 + 0x28bd8,0x16,0x20);
  iVar5 = 0;
  do {
    iVar6 = 0;
    do {
      puVar3 = (unsigned char *)(target_021ed528(arg0,iVar5,iVar6));
      puVar1 = puVar3;
      if (arg1 != 0) {
        puVar1 = *(undefined **)(puVar3 + 8);
      }
      puVar8 = arg0 + iVar6 * 0x174 + iVar5 * 0x2e8 + 0x1099c;
      target_0200ea20(puVar8,(uint)(arg1 != 0 && puVar1 != (undefined *)0x0));
      uVar4 = (byte)puVar8[0x172] & 0xfffffffe;
      puVar8[0x172] = (char)uVar4;
      if (arg1 != 0) {
        uVar4 = *(uint *)(puVar3 + 8);
      }
      if (arg1 != 0 && uVar4 != 0) {
        puVar1 = (undefined *)((*(s32 *)target_021a2bb8) + iVar5 * 0x200 + iVar6 * 0x100);
        iVar2 = target_0220247c(iVar5);
        target_0203d36c(puVar8,puVar1,iVar2);
        if ((*(s32 *)target_021a2bd8) != 0) {
          iVar2 = target_02202ae0(arg0,iVar5,(int)puVar1,(undefined *)0x0);
          puVar8[0x172] = puVar8[0x172] & 0xfe | (byte)iVar2 & 1;
        }
      }
      if ((arg1 == 0) || (*(int *)(puVar3 + 8) != 0)) {
        iVar2 = 0;
      }
      else {
        iVar2 = 1;
      }
      target_0200ea20(arg0 + iVar6 * 0x170 + iVar5 * 0x2e0 + 0x11254,iVar2);
      iVar6 = iVar6 + 1;
    } while (iVar6 < 2);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 3);
  return;
}

