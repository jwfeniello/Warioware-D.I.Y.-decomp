/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateAndLoadTransferRecords ov005_021f01d0_usa_recovered_operand
#define IsCreationHeaderChecksumValid target_0202d95c_a2
#define IsValidArchiveHeader target_0202da58_a1
#define FindTransferRecordSlot target_02202ae0_a4
#define InitFourSlotsInvalid target_021efe84_a2
#define ProcessTransferStateTable target_021efea0_a2
#define GetTransferRecordDateAndApply target_02201554_a2
#define GetTransferRecordDateAndApplyAlt target_02201664_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef signed char schar;
typedef int bool;
#define true 1
#define false 0

struct Data_ValidateRecordChecksum_arg0 {
    u16 field_0;
    u8 padding_2[14];
    u32 field_10;
};
struct Data_IsValidArchiveHeader_arg0 {
    u16 field_0;
    u16 field_2;
};
struct Data_func_ov005_02202ae0_arg0 {
    u8 padding_0[237476];
    u32 field_39fa4;
};
struct Data_func_ov005_02202ae0_arg2 {
    u8 padding_0[24];
    u32 field_18;
    u8 padding_1c[137];
    u8 field_a5;
    u8 padding_a6[46];
    u32 field_d4;
    u8 padding_d8[8];
    u16 field_e0;
    u8 padding_e2[2];
    u32 field_e4;
};
struct Data_func_ov005_021efea0_arg0 {
    u8 padding_0[9512];
    void * field_2528;
    u32 field_252c;
};
struct Data_func_ov005_021f01d0_arg0 {
    u8 padding_0[9512];
    void * field_2528;
    u32 field_252c;
    u8 padding_2530[227956];
    u32 field_39fa4;
};
extern s32 IsCreationHeaderChecksumValid(struct Data_ValidateRecordChecksum_arg0 *, void *);
extern s32 IsValidArchiveHeader(struct Data_IsValidArchiveHeader_arg0 *);
extern s32 FindTransferRecordSlot(struct Data_func_ov005_02202ae0_arg0 *, s32, struct Data_func_ov005_02202ae0_arg2 *, u32 *);
extern void InitFourSlotsInvalid(s32, s32);
extern void ProcessTransferStateTable(struct Data_func_ov005_021efea0_arg0 *, s32);
extern int GetTransferRecordDateAndApply(s32, s32);
extern int GetTransferRecordDateAndApplyAlt(s32, s32);

void ValidateAndLoadTransferRecords(struct Data_func_ov005_021f01d0_arg0 *arg0,int arg1,int arg2,schar *arg3,
                        schar *arg4,int arg5,schar *arg6,schar *arg7,schar *arg8)

{
  bool bVar1;
  bool bVar2;
  struct Data_func_ov005_021f01d0_arg0 *pDVar3;
  struct Data_ValidateRecordChecksum_arg0 *arg0_00;
  int iVar4;
  
  for (; arg1 < arg2; arg1 = arg1 + 1) {
    arg4[arg1] = '\0';
    bVar1 = false;
if (arg7 != 0) bVar1 = (GetTransferRecordDateAndApply((int)arg0,(int)(arg7 + arg1 * 3)) == 0);
    if (((!bVar1) && (arg8 != (schar *)0x0)) &&
       (GetTransferRecordDateAndApplyAlt((int)arg0,(int)(arg8 + arg1 * 3)) == 0)) {
      bVar1 = true;
    }
    if (!bVar1) {
      bVar2 = false;
      arg0_00 = (struct Data_ValidateRecordChecksum_arg0 *)(arg5 + arg1 * 0x100);
      iVar4 = IsValidArchiveHeader((struct Data_IsValidArchiveHeader_arg0 *)arg0_00);
      if ((iVar4 != 0) && (iVar4 = IsCreationHeaderChecksumValid(arg0_00,arg0[1].padding_2530 + 0xf5a8), iVar4 != 0)
         ) {
        bVar2 = true;
      }
      if (!bVar2) {
        bVar1 = true;
      }
    }
    if (arg6 != (schar *)0x0) {
      if (bVar1) {
        InitFourSlotsInvalid((int)arg0,(int)(arg6 + arg1 * 0x10));
      }
      else {
        ProcessTransferStateTable((struct Data_func_ov005_021efea0_arg0 *)arg0,(int)(arg6 + arg1 * 0x10));
      }
    }
    if (bVar1) {
      arg3[arg1] = '\x02';
    }
    else {
      arg3[arg1] = '\x01';
      iVar4 = FindTransferRecordSlot((struct Data_func_ov005_02202ae0_arg0 *)arg0,0,
                                  (struct Data_func_ov005_02202ae0_arg2 *)(arg5 + arg1 * 0x100),(uint *)0x0
                                 );
      arg4[arg1] = (schar)iVar4;
    }
  }
  return;
}
