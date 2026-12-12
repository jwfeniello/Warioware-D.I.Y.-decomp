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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned char undefined;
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

