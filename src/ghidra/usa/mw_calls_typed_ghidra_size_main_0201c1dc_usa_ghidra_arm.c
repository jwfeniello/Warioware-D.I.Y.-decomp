/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleChannelPacketCommand main_0201c1dc_usa_ghidra
#define SetChannelSlotEntry target_0201ae58
#define AddChannelEntry target_0201afa8
#define MarkChannelEntry target_0201b050
#define QueueChannelCommandRecord target_0201be58
#define RemoveMatchingChannelRecords target_0201c0ac
#define UpdateChannelEntryValue target_0201c788
#define UpdateChannelEntryMask target_0201c8e8
#define DispatchChannelEntry target_0201ce94
#define MarkChannelRequestDone target_0201cf28
#define MarkChannelRequestBit target_0201cf74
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
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern void SetChannelSlotEntry();
extern void AddChannelEntry();
extern void MarkChannelEntry();
extern void QueueChannelCommandRecord();
extern void RemoveMatchingChannelRecords();
extern void UpdateChannelEntryValue();
extern void UpdateChannelEntryMask();
extern void DispatchChannelEntry();
extern void MarkChannelRequestDone();
extern void MarkChannelRequestBit();

void HandleChannelPacketCommand(undefined *arg0,undefined *arg1,uchar arg2)

{
  uint arg1_00;
  
  arg1_00 = (uint)arg2;
  switch(*arg1) {
  case 0:
    break;
  case 1:
    if (arg0[0x1514] == arg1[4]) {
      arg0[0x1514] = arg0[0x1514] + '\x01';
    }
    break;
  case 2:
    arg0[0x151a] = 1;
    break;
  case 3:
    SetChannelSlotEntry(arg0,(uint)(byte)arg1[4],arg1[5],*(ushort *)(arg1 + 6),0);
    break;
  case 4:
    AddChannelEntry(arg0,arg2,arg1[8],*(int *)(arg1 + 4));
    break;
  case 5:
    MarkChannelEntry(arg0,arg2,*(int *)(arg1 + 4));
    break;
  case 6:
    MarkChannelRequestDone((int)arg0,arg1_00,*(int *)(arg1 + 4));
    break;
  case 7:
    MarkChannelRequestBit((int)arg0,arg1_00,*(int *)(arg1 + 4));
    break;
  case 8:
    UpdateChannelEntryValue(arg0,arg1_00,*(int *)(arg1 + 4),(uint)(byte)arg1[8],*(int *)(arg1 + 0xc));
    break;
  case 9:
    QueueChannelCommandRecord(arg0,arg2,*(int *)(arg1 + 4),*(int *)(arg1 + 8),(uint)(byte)arg1[0xc]);
    UpdateChannelEntryMask(arg0,arg1_00,*(int *)(arg1 + 4),*(int *)(arg1 + 8),(uint)(byte)arg1[0xc]);
    break;
  case 10:
    RemoveMatchingChannelRecords(arg0,arg2,*(int *)(arg1 + 4),*(int *)(arg1 + 8),(uint)(byte)arg1[0xc]);
    DispatchChannelEntry(arg0,arg1_00,*(int *)(arg1 + 4),*(int *)(arg1 + 8),(uint)(byte)arg1[0xc]);
  }
  return;
}

