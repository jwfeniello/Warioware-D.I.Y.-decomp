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
extern "C" s32 target_02030964_a2(s32, s32);
extern "C" s32 target_02030a34_a3(void *, s32, s32);
extern "C" s32 target_02206288_a3(void *, s32, s32);
extern "C" u8 target_021cb850[];
extern "C" void target_0200ea20_a2(void *, s32);
extern "C" void target_0200ef78_a2(void *, void *);
extern "C" void target_0200f144_a4(void *, void *, u16, s32);
extern "C" void target_02011960_a3(void *, s32, s32);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[49616];
    Object_0200ea20 member_c1d0;
    u8 reserved_c1d1[128407];
    s32 field_2b768;
    u8 reserved_2b76c[168];
    s32 field_2b814;
};
extern "C" void ov019_021f8a94_usa_field_method_members_raw(undefined *arg0,int arg1,int arg2,int arg3,int arg4,int arg5,int arg6)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined *puVar4;
  
  iVar2 = 0;
  do {
    puVar4 = arg0 + (iVar2 + 0x11) * 0x170 + 0xaad0;
    iVar1 = target_02030a34_a3((*(u32 * *)target_021cb850),iVar2,0);
    target_0200ea20_a2(puVar4,iVar1);
    iVar1 = target_02030964_a2((int)(*(u32 * *)target_021cb850),iVar2);
    if (iVar1 == 0) {
      puVar4 = arg0 + (iVar2 + 1) * 0x170 + 0xaad0;
      target_02011960_a3(puVar4,1,0);
      puVar4[0x20] = puVar4[0x20] | 0x80;
      *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xfff;
    }
    else {
      iVar1 = arg3;
      if (arg3 == 0) {
        iVar1 = owner->field_2b768;
      }
      if (arg3 != 0 || iVar2 != iVar1) {
        if ((arg6 == 0) ||
           (iVar1 = target_02206288_a3(arg0,owner->field_2b768,iVar2), iVar1 != 0)) {
          if ((arg5 == 0) && (iVar1 = target_02030a34_a3((*(u32 * *)target_021cb850),iVar2,0), iVar1 == 0)) {
            puVar3 = arg0 + (iVar2 + 1) * 0x170 + 0xaad0;
            target_02011960_a3(puVar3,0,0);
            puVar3[0x20] = puVar3[0x20] | 0x80;
            *(ushort *)(puVar3 + 0x164) = *(ushort *)(puVar3 + 0x164) & 0xfff | 0x2000;
            *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xfff | 0x2000;
          }
          else if ((arg4 == 0) && (iVar1 = target_02030a34_a3((*(u32 * *)target_021cb850),iVar2,0), iVar1 != 0)) {
            puVar3 = arg0 + (iVar2 + 1) * 0x170 + 0xaad0;
            target_02011960_a3(puVar3,0,0);
            puVar3[0x20] = puVar3[0x20] | 0x80;
            *(ushort *)(puVar3 + 0x164) = *(ushort *)(puVar3 + 0x164) & 0xfff | 0x2000;
            *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xfff | 0x2000;
          }
          else {
            puVar3 = arg0 + (iVar2 + 1) * 0x170 + 0xaad0;
            target_02011960_a3(puVar3,0,0);
            puVar3[0x20] = puVar3[0x20] & 0x7f;
            *(ushort *)(puVar3 + 0x164) = *(ushort *)(puVar3 + 0x164) & 0xfff;
            *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xfff;
            if ((arg2 != 0) && (owner->field_2b814 == -1)) {
              owner->field_2b814 = iVar2;
            }
          }
        }
        else {
          puVar3 = arg0 + (iVar2 + 1) * 0x170 + 0xaad0;
          target_02011960_a3(puVar3,0,0);
          puVar3[0x20] = puVar3[0x20] | 0x80;
          *(ushort *)(puVar3 + 0x164) = *(ushort *)(puVar3 + 0x164) & 0xfff | 0x2000;
          *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xfff | 0x2000;
        }
      }
      else {
        puVar3 = arg0 + (iVar2 + 1) * 0x170 + 0xaad0;
        target_02011960_a3(puVar3,0,0);
        puVar3[0x20] = puVar3[0x20] | 0x80;
        *(ushort *)(puVar3 + 0x164) = *(ushort *)(puVar3 + 0x164) & 0xfff | 0x1000;
        *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xfff | 0x1000;
      }
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xf);
  owner->member_c1d0.method_0200ea20((s32)((uint)(*(int *)(arg0 + 0x2b814) != -1)));
  iVar2 = owner->field_2b814;
  if (iVar2 != -1) {
    if (arg1 == 0) {
      target_0200ef78_a2(arg0 + 0xc1d0,arg0 + (iVar2 + 1) * 0x170 + 0xaad0);
    }
    else {
      target_0200f144_a4(arg0 + 0xc1d0,arg0 + (iVar2 + 1) * 0x170 + 0xaad0,8,4);
    }
  }
  return;
}

