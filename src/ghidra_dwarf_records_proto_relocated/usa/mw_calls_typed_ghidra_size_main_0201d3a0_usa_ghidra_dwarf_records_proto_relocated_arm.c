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
typedef unsigned char u8;

typedef int bool;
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

