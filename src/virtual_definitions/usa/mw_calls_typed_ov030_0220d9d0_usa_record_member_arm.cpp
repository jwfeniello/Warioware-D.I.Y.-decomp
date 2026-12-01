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
struct Data_func_ov030_0220d9d0_arg0 {
    u8 padding_0[20];
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 padding_17[11];
    u8 field_22;
};


struct GameObject_ov030_0220d9d0_usa_record_member : Data_func_ov030_0220d9d0_arg0 { int update(void); };
inline int GameObject_ov030_0220d9d0_usa_record_member::update(void) {

  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)this->field_22;
  if (uVar2 == 0) {
    uVar2 = (uint)this->field_15;
  }
  if (this->field_16 < 10) {
    if (this->field_14 == '\x03') {
      return -0xc79c - uVar2;
    }
    if (this->field_14 == '\x04') {
      return -0xc800 - uVar2;
    }
    return -0xc864 - uVar2;
  }
  if (this->field_16 < 0xd) {
    return -52000 - uVar2;
  }
  iVar1 = *(int *)(this->padding_0 + 0x10);
  if (iVar1 == 0) {
    return -50000 - uVar2;
  }
  if (iVar1 == -1) {
    return -0xcb84 - uVar2;
  }
  if (iVar1 == -2) {
    return -0xcbe8 - uVar2;
  }
  if (iVar1 == -3) {
    return -0xcc4c - uVar2;
  }
  if (iVar1 == -4) {
    return -53000 - uVar2;
  }
  if (iVar1 == -5) {
    return -0xcf6c - uVar2;
  }
  if (iVar1 == -6) {
    iVar1 = -0xcfd0 - uVar2;
  }
  return iVar1;
}
extern "C" int ov030_0220d9d0_usa_record_member(struct Data_func_ov030_0220d9d0_arg0 *arg0) {
    return ((GameObject_ov030_0220d9d0_usa_record_member *)arg0)->update();
}

