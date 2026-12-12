/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelSlotEntry main_0201ae58_usa_indexed_structs
#define MemCopyAsm target_020956d8
#define MemCopyWrapper target_0201856c
#define ResetChannelRequest target_020186dc
#define AssertChannelStateMatches target_02018744
#define SetRecordBlockField30 target_02018c00
#define ClearChannelEntryStruct target_0201aed4
#define AddChannelEntry target_0201afa8
#define MarkChannelEntry target_0201b050
#define ClearChannelRecord target_0201b554
#define EnqueueChannelRecord target_0201b9c4
#define UpdateChannelRecordQueue_0201bb20 target_0201bb20
#define EnqueueChannelRecordType7 target_0201bd40
#define QueueChannelCommandRecord target_0201be58
#define UpdateChannelRecordQueue_0201bfc8 target_0201bfc8
#define RemoveMatchingChannelRecords target_0201c0ac
#define UpdateChannelEntryValue target_0201c788
#define UpdateChannelEntryMask target_0201c8e8
#define DispatchChannelEntry target_0201ce94
#define MarkChannelRequestDone target_0201cf28
#define MarkChannelRequestBit target_0201cf74
#define CountActiveChannelSlots target_020199c0
#define ContainsMessage target_0201b97c
#define ComputeChannelMask target_0201c684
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


 MemCopyWrapper();
 ResetChannelRequest();
 AssertChannelStateMatches();
 SetRecordBlockField30();
 target_0201ae58();
 ClearChannelEntryStruct();
 AddChannelEntry();
 MarkChannelEntry();
 ClearChannelRecord();
 EnqueueChannelRecord();
 UpdateChannelRecordQueue_0201bb20();
 EnqueueChannelRecordType7();
 QueueChannelCommandRecord();
 UpdateChannelRecordQueue_0201bfc8();
 RemoveMatchingChannelRecords();
 UpdateChannelEntryValue();
 UpdateChannelEntryMask();
 DispatchChannelEntry();
 MarkChannelRequestDone();
 MarkChannelRequestBit();
 MemCopyAsm();
extern s32 CountActiveChannelSlots();
extern s32 ContainsMessage();
extern s32 ComputeChannelMask();

void SetChannelSlotEntry(u8 *arg0, u32 arg1, u8 arg2, u16 arg3, s32 arg4) {
    u8 *temp_r4;
    s32 temp_ip;
    s8 var_r5;
    u32 temp_r2;
    void *temp_r1;

    if (arg1 >= 0x10U) {
        return;
    }
    temp_ip = arg1 * 0xC;
    temp_r4 = arg0 + 0x1520;
    var_r5 = 1;
    if ((arg2 == *(temp_r4 + temp_ip)) && (arg3 == M2C_FIELD((arg0 + temp_ip), u16 *, 0x1522))) {
        var_r5 = 0;
    }
    temp_r1 = arg0 + temp_ip;
    M2C_FIELD(temp_r1, s8 *, 0x1529) = var_r5;
    *(temp_r4 + temp_ip) = arg2;
    M2C_FIELD(temp_r1, u16 *, 0x1522) = arg3;
    M2C_FIELD(temp_r1, s8 *, 0x1528) = 1;
    temp_r2 = M2C_FIELD(arg0, u32 *, 8);
    if ((temp_r2 != 0) && (arg4 != 0)) {
        MemCopyAsm(arg4, M2C_FIELD(temp_r1, u32 *, 0x1524), temp_r2, arg3);
    }
}
