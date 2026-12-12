/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEditorSlotControlMove ov019_021fd270_usa_layout_values
#define StartWidgetMotion target_0200d78c_a7
#define UpdateAnimationTimer target_0200d814_a1
#define SetControlPositionAndRefresh target_0200ef44_a3
/* NAMES END */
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
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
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
struct Data_UpdateAnimationTimer_arg0 {
    u8 padding_0[36];
    u32 field_24;
};
struct Data_SetControlPositionAndRefresh_arg0 {
    u8 padding_0[20];
    u16 field_14;
    u16 field_16;
};
extern u8 target_02208d3e[];
extern u8 target_02208d40[];
extern void StartWidgetMotion(void *, u16, s16, s16, s16, u8, u8);
extern void UpdateAnimationTimer(struct Data_UpdateAnimationTimer_arg0 *);
extern void SetControlPositionAndRefresh(struct Data_SetControlPositionAndRefresh_arg0 *, s16, s16);

void AnimateEditorSlotControlMove(void *arg0,int arg1,int arg2)

{
  short arg3;
  struct Data_SetControlPositionAndRefresh_arg0 *arg0_00;
  
  arg3 = *(short *)(&(*(s8 *)target_02208d3e) + arg2 * 0x40) - *(short *)(&(*(u8 *)target_02208d3e) + arg1 * 0x40);
  arg0_00 = (struct Data_SetControlPositionAndRefresh_arg0 *)(((int)arg0 + 0xedb0) + arg1 * 0x170);
  SetControlPositionAndRefresh(arg0_00,*(short *)(&(*(u8 *)target_02208d3e) + arg1 * 0x40),
                *(short *)(&(*(u8 *)target_02208d40) + arg1 * 0x40));
  UpdateAnimationTimer((struct Data_UpdateAnimationTimer_arg0 *)(arg0_00[1].padding_0 + 0xc));
  StartWidgetMotion(arg0_00[1].padding_0 + 0xc,0,-1,0,0,'\x02','\x01');
  StartWidgetMotion(arg0_00[1].padding_0 + 0xc,7,-1,arg3,0,'\0','\x01');
  StartWidgetMotion(arg0_00[1].padding_0 + 0xc,8,-1,arg3,0,'\0','\0');
  return;
}
