/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateArrangementBars ov018_021f9cf4_usa_cache_types
#define GenerateMelodyPhraseNotes target_021f9d40
#define DestructWidgetList_02012908 target_02012908
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define NextMicrogameRandomValue target_01ff8024
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_02012898 target_02012898
#define DynamicCast target_020b6384
#define BuildGeneratorMelodicPhrase target_021fa5a8
#define GetScaleDegreeForPitch target_021fadf0
#define GetMessageString target_0200c3cc
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define ConstructMenuControlBase target_0200fe84
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructSceneControlBaseMembers target_0203553c
#define DestructInstrumentPickerPanel target_021e0a34
#define OperatorDelete_02002878 target_02002878
#define PlaySoundEffect target_02005ba4
#define ConstructSceneControlBase target_02008c18
#define ReleaseTileBuffer target_02008dec
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define ConfigurePromptActions_02038290 target_02038290
#define HideTransferPromptControls target_020387d4
#define SetSelectionPromptLayout target_02038880
#define MemCopyAsm target_020956d8
#define ConstructArrayElements target_020b5f70
#define DestroyArray target_020b6020
#define ReleaseSongArrangementResources target_021eeb3c
#define LinkCastChildToSelfAndResetPos target_021f8604
#define ShowSoundSelectionPrompt_021f8ac0 target_021f8ac0
#define HideSoundOptionControls target_021f99f8
#define FillChordRootRhythmTrack target_021f9f20
#define FillSoundPercussionRows target_021fa018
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
extern M2C_UNK ** DestructWidgetList_02012908();
extern M2C_UNK ** DestroySceneObject();
extern M2C_UNK ** DestructTextPanel();
extern s32 NextMicrogameRandomValue();
extern s32 DestroySoundHandle();
extern s32 DestroyMemberAt20();
extern s32 DestructWidget_02012898();
extern s32 DynamicCast();
extern s32 BuildGeneratorMelodicPhrase();
extern s32 GetScaleDegreeForPitch();
extern s8 * GetMessageString();
extern u8 target_01ffe200[];
extern u8 target_020c0544[];
extern u8 target_020c165c[];
extern u8 target_021a2760[];
extern u8 target_02200504[];
extern u8 target_02207820[];
extern u8 target_02207dc4[];
extern u8 target_02208158[];
extern u8 target_02208258[];
extern u8 target_02208398[];
extern u8 target_02208598[];
extern u8 target_02208798[];
extern u8 target_02208ad8[];
extern u8 target_022094d8[];
extern u8 target_0220a244[];
extern u8 target_0220a69c[];
extern u8 target_0220a71c[];
extern u8 target_0220a79c[];
extern u8 target_0220a8a4[];
extern u8 target_0220a964[];
extern u8 target_0220ac1c[];
extern u8 target_0220ad1c[];
extern u8 target_0220ae9c[];
extern u8 target_0220b09c[];
extern u8 target_0220b29c[];
extern u8 target_0220b5dc[];
extern u8 target_0220c3dc[];
extern u8 target_0220c434[];
extern u8 target_0220c528[];
extern u8 target_0220c574[];
extern u8 target_0220c634[];
extern u8 target_0220c774[];
extern u8 target_0220c8f4[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void * ConstructMenuControlBase();
extern void * ConstructMenuControlBaseB();
extern void * ConstructWidgetList_02011758();
extern void * DestructSceneControlBaseMembers();
extern void * DestructInstrumentPickerPanel();
extern void OperatorDelete_02002878();
extern void PlaySoundEffect();
extern void ConstructSceneControlBase();
extern void ReleaseTileBuffer();
extern void SetControlVisibility();
extern void MoveSpriteToObjectPos();
extern void SetEntryAnimation();
extern void ConfigurePromptActions_02038290();
extern void HideTransferPromptControls();
extern void SetSelectionPromptLayout();
extern void MemCopyAsm();
extern void ConstructArrayElements();
extern void DestroyArray();
extern void ReleaseSongArrangementResources();
extern void LinkCastChildToSelfAndResetPos();
extern void ShowSoundSelectionPrompt_021f8ac0();
extern void HideSoundOptionControls();
extern void GenerateMelodyPhraseNotes();
extern void FillChordRootRhythmTrack();
extern void FillSoundPercussionRows();

void GenerateArrangementBars(undefined *arg0, int arg1)
{
  int arg2;
  arg0[0x351a] = 0x18;
  arg0[0x351b] = 0;
  for (arg2 = 0; arg2 < ((int) ((uint) (((unsigned int)((byte) arg0[0x350f])) >> 2))); arg2 = arg2 + 1)
  {
    GenerateMelodyPhraseNotes(arg0, (arg2 * 0x114) + arg1, arg2);
  }

  return;
}
