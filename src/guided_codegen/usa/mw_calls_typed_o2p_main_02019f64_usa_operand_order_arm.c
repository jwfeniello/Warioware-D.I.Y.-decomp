/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelManagerSlots main_02019f64_usa_operand_order
#define ReleaseChannelSlotByPointer target_02019b7c
#define ReleaseAllChannelSlots target_02019bd4
#define ResetChannelSlots target_0201a040
#define FreeChannelBuffers_0201a950 target_0201a950
#define FreeChannelBuffers_0201ac50 target_0201ac50
#define CallChannelFreeCallback target_0201e2ac
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

extern u8 target_021a2b34[];
extern void ReleaseChannelSlotByPointer();
extern void ReleaseAllChannelSlots();
extern void ResetChannelSlots();
extern void FreeChannelBuffers_0201a950();
extern void FreeChannelBuffers_0201ac50();
extern void CallChannelFreeCallback();

void ResetChannelManagerSlots(undefined *arg0)

{
  ResetChannelSlots(arg0);
  ReleaseAllChannelSlots(arg0);
  ReleaseChannelSlotByPointer(arg0,arg0 + 0x8f4);
  ReleaseChannelSlotByPointer(arg0,arg0 + 0x944);
  u32 *global = (*(u32 * *)target_021a2b34);
  if (*(int *)(arg0 + 0x1620) != 0) {
    CallChannelFreeCallback(global,*(int *)(arg0 + 0x1620));
    *(undefined4 *)(arg0 + 0x1620) = 0;
  }
  *(undefined4 *)(arg0 + 0x1624) = 0;
  *(undefined4 *)(arg0 + 0x1628) = 0;
  FreeChannelBuffers_0201ac50(arg0);
  FreeChannelBuffers_0201a950(arg0);
  return;
}
