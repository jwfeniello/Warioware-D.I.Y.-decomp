/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitResourceBufferPool main_0200ac60_usa_ghidra_dwarf_records_proto_relocated
#define NNS_G2dGetNewOamManagerInstanceAsFastTransferMode target_02088b00_a4
#define InitBufferPool target_02089220_a7
#define SetNonNullCallbacks target_02089290_a2
#define FillBuffer16Wrapper target_02088a40_a0
#define LockMutex_021a0b70 target_0200b438
#define LockMutex_021a0b8c target_0200b44c
#define UnlockMutex_021a0b70 target_0200b460
#define UnlockMutex_021a0b8c target_0200b474
#define AddMainOamEntry target_0200b488
#define AddSubOamEntry target_0200b4a4
#define FreeToHeapA0B70_0200b4c0 target_0200b4c0
#define FreeToHeapA0B8C target_0200b4d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
struct Data_InitResourceBufferPool_arg0 {
    u8 padding_0[7136];
    u32 field_1be0;
};
struct Data_NNS_G2dGetNewOamManagerInstanceAsFastTransferMode_arg0 {
    u32 field_0;
    u16 field_4;
    u16 field_6;
    u16 field_8;
    u16 field_a;
    u16 field_c;
    u16 field_e;
    u16 field_10;
    u8 padding_12[2];
    u32 field_14;
};
struct Data_InitBufferPool_arg0 {
    u32 field_0;
    u16 field_4;
    u8 padding_6[2];
    u32 field_8;
    u16 field_c;
    u16 field_e;
    u8 padding_10[4];
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u8 padding_28[4];
    u32 field_2c;
};
struct Data_SetNonNullCallbacks_arg0 {
    u8 padding_0[24];
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
};
struct Data_SetNonNullCallbacks_arg1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
};
extern s32 FillBuffer16Wrapper(void);
extern s32 NNS_G2dGetNewOamManagerInstanceAsFastTransferMode(struct Data_NNS_G2dGetNewOamManagerInstanceAsFastTransferMode_arg0 *, s16, s32, s32);
extern s32 InitBufferPool(struct Data_InitBufferPool_arg0 *, void *, s32, s32, void *, s32, void *);
extern s32 SetNonNullCallbacks(struct Data_SetNonNullCallbacks_arg0 *, struct Data_SetNonNullCallbacks_arg1 *);
extern void LockMutex_021a0b70();
extern void LockMutex_021a0b8c();
extern void UnlockMutex_021a0b70();
extern void UnlockMutex_021a0b8c();
extern void AddMainOamEntry();
extern void AddSubOamEntry();
extern void FreeToHeapA0B70_0200b4c0();
extern void FreeToHeapA0B8C();

void InitResourceBufferPool(struct Data_InitResourceBufferPool_arg0 *arg0)

{
  struct Data_SetNonNullCallbacks_arg1 DStack_1c;
  
  FillBuffer16Wrapper();
  NNS_G2dGetNewOamManagerInstanceAsFastTransferMode((struct Data_NNS_G2dGetNewOamManagerInstanceAsFastTransferMode_arg0 *)arg0,0,0x80,0);
  NNS_G2dGetNewOamManagerInstanceAsFastTransferMode((struct Data_NNS_G2dGetNewOamManagerInstanceAsFastTransferMode_arg0 *)(arg0->padding_0 + 0x1c),0,0x80,1);
  InitBufferPool((struct Data_InitBufferPool_arg0 *)(arg0->padding_0 + 0x38),arg0->padding_0 + 0x1098,0x20,
                0x80,arg0->padding_0 + 0x98,0x20,arg0->padding_0 + 0x1698);
  InitBufferPool((struct Data_InitBufferPool_arg0 *)(arg0->padding_0 + 0x68),arg0->padding_0 + 0x1398,0x20,
                0x80,arg0->padding_0 + 0x898,0x20,arg0->padding_0 + 0x1918);
  DStack_1c.field_0 = (uint)LockMutex_021a0b70;
  DStack_1c.field_4 = (uint)UnlockMutex_021a0b70;
  DStack_1c.field_8 = (uint)AddMainOamEntry;
  DStack_1c.field_c = (uint)FreeToHeapA0B70_0200b4c0;
  SetNonNullCallbacks((struct Data_SetNonNullCallbacks_arg0 *)(arg0->padding_0 + 0x38),&DStack_1c);
  DStack_1c.field_0 = (uint)LockMutex_021a0b8c;
  DStack_1c.field_4 = (uint)UnlockMutex_021a0b8c;
  DStack_1c.field_8 = (uint)AddSubOamEntry;
  DStack_1c.field_c = (uint)FreeToHeapA0B8C;
  SetNonNullCallbacks((struct Data_SetNonNullCallbacks_arg0 *)(arg0->padding_0 + 0x68),&DStack_1c);
  arg0->field_1be0 = 0;
  return;
}

