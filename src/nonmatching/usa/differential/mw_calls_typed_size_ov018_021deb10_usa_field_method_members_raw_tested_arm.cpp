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
extern "C" void target_0200aa2c(...);
extern "C" void target_0200d814(...);
extern "C" void target_0200e560(...);
extern "C" void target_0200ea20(...);
extern "C" void target_02011960(...);
extern "C" void target_021dee6c(...);
extern "C" void target_021dfe80(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[32];
    u8 field_20;
    u8 reserved_21[863];
    Object_0200ea20 member_380;
    u8 reserved_381[2855];
    u8 field_ea8;
    u8 reserved_ea9[323];
    u16 field_fec;
    u8 reserved_fee[34];
    u16 field_1010;
    u8 reserved_1012[330];
    u16 field_115c;
    u16 field_115e;
    u8 reserved_1160[32];
    u16 field_1180;
    u16 field_1182;
    u8 reserved_1184[3272];
    u16 field_1e4c;
    u16 field_1e4e;
    u8 reserved_1e50[40];
    u8 field_1e78;
    u8 reserved_1e79[323];
    u16 field_1fbc;
    u16 field_1fbe;
    u8 reserved_1fc0[5884];
    u16 field_36bc;
    u16 field_36be;
    u8 reserved_36c0[32];
    u16 field_36e0;
    u16 field_36e2;
    u8 reserved_36e4[1108];
    u8 field_3b38;
    u8 reserved_3b39[671];
    Object_0200ea20 member_3dd8;
    u8 reserved_3dd9[3547];
    u16 field_4bb4;
    u16 field_4bb6;
    u8 reserved_4bb8[40];
    u8 field_4be0;
    u8 reserved_4be1[323];
    u16 field_4d24;
    u16 field_4d26;
    u8 reserved_4d28[11772];
    u16 field_7b24;
    u16 field_7b26;
    u8 reserved_7b28[32];
    u16 field_7b48;
    u16 field_7b4a;
    u8 reserved_7b4c[1108];
    u8 field_7fa0;
    u8 reserved_7fa1[719];
    s32 field_8270;
    u8 field_8274;
    u8 reserved_8275[3];
    u32 field_8278;
};
extern "C" void ov018_021deb10_usa_field_method_members_raw(void *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  byte bVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  
  owner->member_380.method_0200ea20((s32)((uint)(*(int *)((int)((u8 *)arg0) + 0x8270) != 4)));
  owner->member_3dd8.method_0200ea20((s32)((uint)(*(int *)((int)((u8 *)arg0) + 0x8270) == 4)));
  iVar3 = 0;
  if (owner->field_8270 == 4) {
    do {
      pvVar4 = (void *)((int)((u8 *)arg0) + iVar3 * 0x170 + 0x3eb0);
      target_02011960(pvVar4,0,0);
      target_0200ea20(pvVar4,1);
      *(byte *)((int)((u8 *)pvVar4) + 0x40) = *(byte *)((int)((u8 *)pvVar4) + 0x40) & 0xfe | 1;
      target_0200d814((void *)((int)((u8 *)pvVar4) + 0x24));
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0x2f);
    iVar3 = ((owner->field_8274 & 7) + 1) * 0x170;
    owner->field_7b24 = 0;
    owner->field_7b26 = 0;
    owner->field_7b48 = *(undefined2 *)((int)((u8 *)arg0) + iVar3 + 0x3ec4);
    owner->field_7b4a = *(undefined2 *)((int)((u8 *)arg0) + iVar3 + 0x3ec6);
    target_0200d814((void *)((int)((u8 *)arg0) + 0x7f84));
    owner->field_7fa0 = owner->field_7fa0 & 0xfe;
    owner->field_4be0 = owner->field_4be0 & 0xfe;
    owner->field_4bb4 = 0x29;
    owner->field_4bb6 = 0x68;
    owner->field_4d24 = 0x40;
    owner->field_4d26 = 0x38;
    target_0200e560((void *)((int)((u8 *)arg0) + 0x4d10),-0x17,0x30);
    owner->field_20 = owner->field_20 & 0x7f;
  }
  else {
    do {
      pvVar4 = (void *)((int)((u8 *)arg0) + iVar3 * 0x170 + 0x458);
      target_02011960(pvVar4,0,0);
      target_0200ea20(pvVar4,1);
      target_0200d814((void *)((int)((u8 *)pvVar4) + 0x24));
      iVar3 = iVar3 + 1;
      *(byte *)((int)((u8 *)pvVar4) + 0x40) = *(byte *)((int)((u8 *)pvVar4) + 0x40) & 0xfe | 1;
    } while (iVar3 < 0x28);
    bVar1 = owner->field_8274;
    iVar3 = (6 - (uint)(bVar1 >> 3)) * 0x170;
    *(byte *)((int)((u8 *)arg0) + iVar3 + 0x498) = *(byte *)((int)((u8 *)arg0) + iVar3 + 0x498) & 0xfe;
    owner->field_fec = 0;
    owner->field_1010 = *(undefined2 *)((int)((u8 *)arg0) + iVar3 + 0x46c);
    iVar2 = ((bVar1 & 7) + 10) * 0x170;
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x10a0),*(short *)((int)((u8 *)arg0) + iVar3 + 0x598));
    owner->field_1180 = 0;
    owner->field_1182 = 0;
    owner->field_115c = *(undefined2 *)((int)((u8 *)arg0) + iVar3 + 0x46c);
    owner->field_115e = 0x34;
    owner->field_36bc = 0;
    owner->field_36be = 0;
    owner->field_36e0 = *(undefined2 *)((int)((u8 *)arg0) + iVar2 + 0x46c);
    owner->field_36e2 = *(undefined2 *)((int)((u8 *)arg0) + iVar2 + 0x46e);
    owner->field_ea8 = owner->field_ea8 & 0xfe;
    target_0200d814((void *)((int)((u8 *)arg0) + 0x3b1c));
    owner->field_3b38 = owner->field_3b38 & 0xfe;
    owner->field_1e78 = owner->field_1e78 & 0xfe;
    owner->field_1e4c = 0x29;
    owner->field_1e4e = 0x78;
    owner->field_1fbc = 0x40;
    owner->field_1fbe = 0x48;
    target_0200e560((void *)((int)((u8 *)arg0) + 0x1fa8),-0x17,0x30);
    owner->field_20 = owner->field_20 & 0x7f;
  }
  target_021dfe80(arg0);
  if (owner->field_8270 == 4) {
    pvVar4 = (void *)((int)((u8 *)arg0) + 0x4ba0);
  }
  else {
    pvVar4 = (void *)((int)((u8 *)arg0) + 0x1e38);
  }
  target_021dee6c(arg0,pvVar4);
  if (owner->field_8270 == 4) {
    pvVar4 = (void *)((int)((u8 *)arg0) + 0x4d10);
  }
  else {
    pvVar4 = (void *)((int)((u8 *)arg0) + 0x1fa8);
  }
  target_021dee6c(arg0,pvVar4);
  owner->field_8278 = 0x10;
  return;
}

