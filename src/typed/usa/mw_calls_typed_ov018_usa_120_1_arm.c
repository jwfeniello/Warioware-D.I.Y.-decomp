/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundControlSelectionPrompt_021f1c64 ov018_021f1c64_usa_typed
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSelectionPromptLayout target_02038880
#define RestoreSoundControlGrid target_021f1d08
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern signed char * GetMessageString();
extern void ActivateButtonAndPlaySound();
extern void SetSelectionPromptLayout();
extern void RestoreSoundControlGrid();

void  OpenSoundControlSelectionPrompt_021f1c64(void *a1, int a2)
{
  char *v3; 

  ActivateButtonAndPlaySound((int)a1, (void *)a2, 0, 1, 0);
  v3 = GetMessageString((int)((void *)0x21A2760u), 1441801);
  SetSelectionPromptLayout(
    a1,
    1,
    0,
    0x1Eu,
    0x15u,
    9,
    2,
    0xCu,
    2u,
    (int)a1 + 9472,
    (int)v3,
    544,
    0,
    1,
    2,
    11,
    12);
  RestoreSoundControlGrid(a1);
}

