/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyGeneratedPatternToSongRecords ov018_021fa2ac_usa_recovered_types
#define MemCopyAsm target_020956d8_a3
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;

typedef unsigned int uint;
typedef unsigned char uchar;
typedef int bool;

struct Data_func_ov018_021fa2ac_arg0 {
    u8 padding_0[13583];
    u8 field_350f;
    u8 padding_3510[9];
    s8 field_3519;
    u8 padding_351a[114];
    u8 * field_358c;
};
extern void MemCopyAsm(void *, u32, u32);

void CopyGeneratedPatternToSongRecords(struct Data_func_ov018_021fa2ac_arg0 *arg0,int arg1)

{
  int iVar1;
  int iVar2;
  
  for (iVar1 = 0; iVar1 < (int)(uint)((unsigned int)arg0->field_350f >> 2); iVar1 = iVar1 + 1) {
    iVar2 = iVar1 * 0x114 + arg1;
    *(uchar *)(iVar2 + 0x104) = arg0->field_358c[arg0->field_3519 * 0x84 + 1];
    *(uchar *)(iVar2 + 0x10e) = arg0->field_358c[arg0->field_3519 * 0x84];
    MemCopyAsm(arg0->field_358c + arg0->field_3519 * 0x84 + 4,iVar2 + 0x80,0x80);
  }
  return;
}
