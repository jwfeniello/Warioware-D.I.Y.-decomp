/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrainReceivedPackets main_0201d3a0_usa_ghidra_dwarf_records_proto_relocated
#define GetPoolEntryInfo target_0201aaec_a2
#define AdvanceSlotQueue target_0201ab54_a1
#define ReceiveChannelPacket target_0201d00c_a4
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
struct Data_GetPoolEntryInfo_arg0 {
    u8 padding_0[16];
    u8 * field_10;
    u32 * field_14;
    u32 field_18;
    u8 padding_1c[8];
    u32 field_24;
};
struct Data_GetPoolEntryInfo_arg1 {
    u8 field_0;
    u8 padding_1[3];
    u32 field_4;
    u32 field_8;
};
struct Data_AdvanceSlotQueue_arg0 {
    u8 padding_0[24];
    u32 field_18;
    u8 padding_1c[4];
    u32 field_20;
    u32 field_24;
};
struct Data_ReceiveChannelPacket_arg0 {
    u8 padding_0[4];
    u8 field_4;
    u8 padding_5[5392];
    u8 field_1515;
};
struct Data_ReceiveChannelPacket_arg2 {
    u8 padding_0[2];
    u16 field_2;
};
extern s32 GetPoolEntryInfo(struct Data_GetPoolEntryInfo_arg0 *, struct Data_GetPoolEntryInfo_arg1 *);
extern void AdvanceSlotQueue(struct Data_AdvanceSlotQueue_arg0 *);
extern void ReceiveChannelPacket(struct Data_ReceiveChannelPacket_arg0 *, u8, struct Data_ReceiveChannelPacket_arg2 *, s32);

void DrainReceivedPackets(void *arg0)

{
  int iVar1;
  struct Data_GetPoolEntryInfo_arg1 DStack_18;
  
  while (iVar1 = GetPoolEntryInfo(arg0,&DStack_18), iVar1 != 0) {
    ReceiveChannelPacket(arg0,DStack_18.field_0,(struct Data_ReceiveChannelPacket_arg2 *)DStack_18.field_4,
                  DStack_18.field_8);
    AdvanceSlotQueue(arg0);
  }
  return;
}

