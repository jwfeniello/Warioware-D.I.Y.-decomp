/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatTransferMessageText ov005_021decc0_usa_glyph_copy
#define GetTransferContext_020263b8 target_020263b8
#define CallAndReturnNonZero target_020265e0
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef int bool;
extern M2C_UNK * GetTransferContext_020263b8();
extern s32 CallAndReturnNonZero();
extern s8 * GetMessageString();
extern u8 gMessageBank[];

void FormatTransferMessageText(signed char *arg0,int arg1,int arg2)

{
  char cVar1;
  signed char *puVar2;
  int iVar3;
  int iVar4;
  char acStack_28 [16];
  
  puVar2 = (signed char *)GetMessageString(((u32)gMessageBank),0x1f);
  GetTransferContext_020263b8();
  CallAndReturnNonZero((int)acStack_28,arg1,arg2);
  iVar3 = 0;
  do {
    cVar1 = acStack_28[iVar3];
    iVar4 = 0;
    do {
      arg0[iVar4 + iVar3 * 3] = puVar2[iVar4 + (cVar1 + -0x30) * 3];
      iVar4 = iVar4 + 1;
    } while (iVar4 < 3);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xc);
  arg0[0x24] = 0;
  return;
}
