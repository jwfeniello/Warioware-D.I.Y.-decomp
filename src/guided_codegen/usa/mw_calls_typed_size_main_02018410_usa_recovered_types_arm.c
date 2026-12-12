/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicPitchLevel main_02018410_usa_recovered_types
#define ReadMicSamples target_02017914
#define DetectPitch target_02017ba8
#define AdvanceSampleRingBuffer target_02017e8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;

extern s32 ReadMicSamples();
extern void DetectPitch();
extern void AdvanceSampleRingBuffer();

void UpdateMicPitchLevel(undefined *arg0)

{
  uint uVar1;
  undefined1 auStack_208 [512];
  
  *(int *)(arg0 + 0x1030) = *(int *)(arg0 + 0x1030) + 1;
  if ((((struct { unsigned char flag:1; } *)&arg0[0x1034])->flag) != 0) {
    uVar1 = 0;
    if (0x22 < *(int *)(arg0 + 0x1030)) {
      ReadMicSamples(arg0,(int)auStack_208,0x200);
      DetectPitch(arg0 + 0x30,auStack_208);
      uVar1 = *(uint *)(arg0 + 0xfb8);
    }
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    if (0xff < (int)uVar1) {
      uVar1 = 0xff;
    }
    AdvanceSampleRingBuffer(arg0 + 0xfd4,uVar1 & 0xff);
  }
  return;
}
