/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadScriptedTouchPosition main_0204d0bc_usa_field_access
#define GetTouchPosition target_020059b4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define ResetBackgroundLayers target_02009b20
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define AttachSpriteWidgetToVector target_020114b0
#define ShowControlWithParams target_02012198
#define HideControlAndRefresh target_02045e50
#define CheckScriptSceneReady target_02046d6c
#define ShutdownSceneResources_0204e794 target_0204e794
#define SumAnimFrameDurations target_0204f2b4
#define SetSpriteParam08 target_0204f530
#define SetSpriteParam0C target_0204f558
#define CallWithStride4 target_0204fbf4
#define RecvIntoBuffer target_02060e18
#define GetArrayElement16 target_02088374
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define InitStaticObjectsWithAtExit target_020a78f4
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
#define memcmp target_020a8d1c
#define Strlen_020ab40c target_020ab40c
#define strncmp target_020ab684
#define ResolveScriptVariableOperandS8 target_0204d2f8
#define ResolveScriptVariableOperandS8B target_0204d3b4
#define GetMessageString target_0200c3cc
#define SetThreeChildrenAndFlag target_0204f4ac
#define GetSceneRecordProgress target_0202a4b4
#define GetSlotValue3Alt target_0204f4e0
#define OS_GetTick target_02094654
#define GetScriptVariableSlot target_02048db8
#define DestructSceneObjects target_0204d598
#define DeletingDestructSceneObjects target_0204d67c
#define DoNothing_02000b98 target_02000b98
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define FreeResourceSlot target_0200c390
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define SetSceneRecordProgress target_0202a4a0
#define InitializeScenePromptControls target_02035678
#define ConfigurePromptWindow_020386ec target_020386ec
#define SizePromptToText target_020388fc
#define InitSceneScriptControls target_02039d9c
#define GetScenePromptConfig target_0203a2dc
#define InitSceneScriptSpriteControl target_02046ca8
#define BindSceneScriptControls target_0204ed34
#define SetSceneEntryChildVisibility target_0204f500
#define ApplySpriteEntryParams target_0204f580
#define FreeEntryListWithCallbacks target_0204f7b8
#define gsimalloc target_020511fc
#define gsirealloc target_02051214
#define gsifree target_0205122c
#define MD5Init target_0208766c
#define MD5Update target_02087678
#define OS_GetMacAddress target_02094c8c
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define MemCopyBytes target_020a8c44
#define MemMove target_020a8c64
#define StrToLongBase10 target_020ad0a4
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
#define SHIDWORD(v) (((s32 *)&(v))[1])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int LoadTwoResources();
extern int ResetMenuSoundState();
extern int ResetBackgroundLayers();
extern int LoadAndRegisterPaletteFile();
extern int LoadAndRegisterTextureFile();
extern int AttachSpriteWidgetToVector();
extern int ShowControlWithParams();
extern int HideControlAndRefresh();
extern int CheckScriptSceneReady();
extern int ShutdownSceneResources_0204e794();
extern int SumAnimFrameDurations();
extern int SetSpriteParam08();
extern int SetSpriteParam0C();
extern int CallWithStride4();
extern int target_020500e8();
extern int target_020500fc();
extern int target_02050140();
extern int target_020501f4();
extern int target_02050380();
extern int target_020504d8();
extern int target_02050be0();
extern int target_02051770();
extern int target_0205330c();
extern int target_0205340c();
extern int target_02056f1c();
extern int target_0205701c();
extern int target_02057304();
extern int target_02057324();
extern int target_0205756c();
extern int target_020576ac();
extern int target_02057848();
extern int target_0205cc78();
extern int target_0205eb30();
extern int target_0205f760();
extern int target_02060b9c();
extern int RecvIntoBuffer();
extern int target_02060f68();
extern int target_02063a80();
extern int target_02065750();
extern int target_0206579c();
extern int target_020657d8();
extern int target_02066fe0();
extern int target_02069ec4();
extern int target_02069ee4();
extern int target_02069fbc();
extern int target_0206a23c();
extern int target_02072070();
extern int target_020720d4();
extern int target_02072248();
extern int target_0207a358();
extern int target_0207b43c();
extern int target_0207b504();
extern int target_0207b528();
extern int target_0207b564();
extern int target_0207b9d0();
extern int target_0207bf40();
extern int target_0207c324();
extern int target_0207c784();
extern int target_0207c968();
extern int target_0207cc44();
extern int target_0207ccc8();
extern int target_0207cce4();
extern int target_0207cd58();
extern int target_0207cd80();
extern int GetArrayElement16();
extern int target_02092cfc();
extern int OS_CreateThread();
extern int WakeThreadLocked();
extern int target_0209397c();
extern int target_02093a10();
extern int target_02093b50();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int target_020a67b8();
extern int InitStaticObjectsWithAtExit();
extern int DestructAndReturnSelf_020a8cb0();
extern int memcmp();
extern int Strlen_020ab40c();
extern int strncmp();
extern signed char * target_020ab7b4();
extern signed char ResolveScriptVariableOperandS8();
extern signed char ResolveScriptVariableOperandS8B();
extern u8 target_020b8718[];
extern u8 target_020c28d0[];
extern u8 target_020c29cc[];
extern u8 target_020c2ce8[];
extern u8 target_020c2cf0[];
extern u8 target_020c2cfc[];
extern u8 target_020c2d08[];
extern u8 target_020c2d18[];
extern u8 target_020c2d28[];
extern u8 target_020c2d34[];
extern u8 target_020c2d40[];
extern u8 target_020c2d4c[];
extern u8 target_020c41cc[];
extern u8 target_020c48cc[];
extern u8 target_020c48dc[];
extern u8 target_020c4958[];
extern u8 target_020c495c[];
extern u8 target_020c4988[];
extern u8 target_020c4990[];
extern u8 target_020c49a0[];
extern u8 target_020c49a8[];
extern u8 target_020c49b0[];
extern u8 target_020c49b8[];
extern u8 target_020c49c0[];
extern u8 target_020c49c8[];
extern u8 target_020c49f0[];
extern u8 target_020c4bd4[];
extern u8 target_020c4c10[];
extern u8 target_020c5b3c[];
extern u8 target_020c5b48[];
extern u8 target_020c5bac[];
extern u8 target_020c69d4[];
extern u8 target_020c7028[];
extern u8 target_020c7084[];
extern u8 target_020c7960[];
extern u8 target_020c7964[];
extern u8 target_020c796c[];
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a2760[];
extern u8 target_021a2d24[];
extern u8 target_021cc990[];
extern u8 target_021cc9dc[];
extern u8 target_021cca7c[];
extern u8 target_021cca94[];
extern u8 target_021ccaa4[];
extern u8 target_021ccab8[];
extern u8 target_021ccaf8[];
extern u8 target_021cd208[];
extern u8 target_021cd254[];
extern u8 target_021cd45c[];
extern u8 target_021cdb44[];
extern u8 target_021cdbc4[];
extern u8 target_021cdbce[];
extern u8 target_021cdc88[];
extern u8 target_021cdcec[];
extern u8 target_021cddac[];
extern u8 target_021ce02c[];
extern u8 target_021ceb80[];
extern u8 target_021cf380[];
extern u8 target_021d4680[];
extern unsigned char * GetMessageString();
extern unsigned int * SetThreeChildrenAndFlag();
extern unsigned int GetSceneRecordProgress();
extern unsigned int GetSlotValue3Alt();
extern unsigned int target_02050664();
extern unsigned int target_02051608();
extern unsigned int target_020551f8();
extern unsigned int target_02055200();
extern unsigned int target_0206f3e4();
extern unsigned int target_020937b0();
extern unsigned int target_020937e4();
extern unsigned long long OS_GetTick();
extern unsigned short * GetTouchPosition();
extern unsigned short target_0206f448();
extern unsigned short target_0207b388();
extern unsigned short target_0207b458();
extern void * GetScriptVariableSlot();
extern void * DestructSceneObjects();
extern void * DeletingDestructSceneObjects();
extern void * target_020672cc();
extern void * target_0207cbe0();
extern void DoNothing_02000b98();
extern void DestructSceneBase();
extern void ApplyDisplaySettings();
extern void PlaySoundEffect();
extern void LoadBackgroundDefault();
extern void LoadBgPaletteSlot();
extern void LoadCharacterGraphicsFile();
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void SetSpriteAnimationIndex();
extern void LoadSceneCharResource();
extern void FreeResourceSlot();
extern void SetControlVisibility();
extern void MoveWidgetToAbsolutePositionAlt();
extern void RestartControlAnimation();
extern void AttachChildToVector_02010eb0();
extern void SetWidgetListVisibility();
extern void SetSpriteAnimParams();
extern void SetSceneRecordProgress();
extern void InitializeScenePromptControls();
extern void ConfigurePromptWindow_020386ec();
extern void SizePromptToText();
extern void InitSceneScriptControls();
extern void GetScenePromptConfig();
extern void InitSceneScriptSpriteControl();
extern void BindSceneScriptControls();
extern void SetSceneEntryChildVisibility();
extern void ApplySpriteEntryParams();
extern void FreeEntryListWithCallbacks();
extern void target_0204fd30();
extern void target_02050520();
extern void target_0205052c();
extern void target_02050538();
extern void target_020506bc();
extern void target_02050bc4();
extern void gsimalloc();
extern void gsirealloc();
extern void gsifree();
extern void target_02051740();
extern void target_02051a64();
extern void target_02058030();
extern void target_02059fc8();
extern void target_0205a01c();
extern void target_02061350();
extern void target_02067160();
extern void target_0206a260();
extern void target_0206f47c();
extern void target_0206fbc4();
extern void target_020716c4();
extern void target_020716f4();
extern void target_02071794();
extern void target_02071db4();
extern void target_02071f48();
extern void target_02078590();
extern void target_0207ad40();
extern void target_0207baa0();
extern void target_0207be18();
extern void target_0207c868();
extern void MD5Init();
extern void MD5Update();
extern void target_02093548();
extern void OS_GetMacAddress();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void MemCopyBytes();
extern void MemMove();
extern void StrToLongBase10();

void  ReadScriptedTouchPosition(void *a1)
{
  unsigned short *v2; 
  unsigned short v3; 

  if ( *((u32 *)a1 + 72) != 0 )
  {
    v2 = (unsigned short *)GetTouchPosition(((void *)target_020c97d8));
    v3 = 1;
    while ( v2 != 0 )
    {
      if ( v2[2] != 0 )
      {
        *(u32 *)(*((u32 *)a1 + 72) + 244) = 0;
        MoveWidgetToAbsolutePositionAlt(*((void **)a1 + 72), (short)*v2, (short)(v2[1] + 192), v3, 1u);
        return;
      }
      v2 += 4 * *((unsigned char *)a1 + 220);
      ++v3;
      if ( (unsigned int)v2 >= *((u32 *)a1 + 194) + 8 * *((u32 *)a1 + 56) )
        return;
    }
  }
}
