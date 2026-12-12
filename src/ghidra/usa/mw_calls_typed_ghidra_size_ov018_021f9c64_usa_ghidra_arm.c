/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseGeneratedRhythmPatterns ov018_021f9c64_usa_ghidra
#define ChooseGeneratorPhrase target_021fa498
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
extern s32 ChooseGeneratorPhrase();

void ChooseGeneratedRhythmPatterns(undefined *arg0)

{
  int iVar1;
  int iVar2;
  
  for (iVar2 = 0; iVar2 < (int)(uint)(byte)arg0[0x350f]; iVar2 = iVar2 + 1) {
    iVar1 = 2;
    if (iVar2 == 0) {
      iVar1 = 1;
    }
    else if (iVar2 == (byte)arg0[0x350f] - 1) {
      iVar1 = 4;
    }
    iVar1 = ChooseGeneratorPhrase(arg0,0,(uint)(byte)arg0[0x350d],iVar1);
    arg0[iVar2 + 0x3511] = (char)iVar1;
  }
  iVar2 = ChooseGeneratorPhrase(arg0,1,(uint)(byte)arg0[0x350d],0);
  arg0[0x3519] = (char)iVar2;
  return;
}

