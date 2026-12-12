/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferResourceData ov005_021ded54_usa_ghidra_callback
#define MemFill32_0209561c target_0209561c_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
struct Data_func_ov005_021ded54_arg0 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 padding_3[1];
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u8 padding_1c[1812];
    u8 field_730;
    u8 padding_731[19];
    u32 field_744;
    u32 field_748;
    u32 field_74c;
    u32 field_750;
    u32 field_754;
    u32 field_758;
    u32 field_75c;
    u8 padding_760[4];
    u32 field_764;
    u32 field_768;
    u32 field_76c;
};
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" void MemFill32_0209561c(u32, s32, u32);

extern "C" void * LoadTransferResourceData(struct Data_func_ov005_021ded54_arg0 *arg0)

{
  int iVar1;
  int iVar2;
  
  arg0->field_0 = '\0';
  arg0->field_1 = '\0';
  arg0->field_2 = '\0';
  arg0->field_4 = 3;
  arg0->field_8 = 3;
  *reinterpret_cast<Callback *>(&(arg0->field_c)) = 0;
  *reinterpret_cast<Callback *>(&(arg0->field_14)) = 0;
  arg0->field_744 = 0;
  arg0->field_748 = 0;
  arg0->field_74c = 0;
  arg0->field_750 = 0;
  MemFill32_0209561c((uint)arg0->padding_1c,0,0x40);
  MemFill32_0209561c((uint)(arg0->padding_1c + 0x40),0,0xc);
  MemFill32_0209561c((uint)(arg0->padding_1c + 0x4c),0,0xc);
  MemFill32_0209561c((uint)(arg0->padding_1c + 0x70),0,600);
  iVar1 = 0;
  do {
    arg0->padding_1c[iVar1 * 0x13 + 0x2c8] = '\0';
    arg0->padding_1c[iVar1 + 0x67e] = '\0';
    arg0->padding_1c[iVar1 + 0x6b0] = '\0';
    iVar2 = iVar1 + 1;
    arg0->padding_1c[iVar1 + 0x6e2] = '\0';
    iVar1 = iVar2;
  } while (iVar2 < 0x32);
  arg0->field_730 = '\0';
  arg0->field_754 = 0;
  arg0->field_758 = 1;
  arg0->field_75c = 1;
  arg0->field_764 = 0;
  arg0->field_768 = 0;
  arg0->field_76c = 0;
  return arg0;
}

