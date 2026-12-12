/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScriptObjectMessage main_0204bdcc_usa_ast
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
#define ResolveScriptVariableOperandS32 target_0204ce94
#define DynamicCast target_020b6384
#define LoadTwoResources target_0200136c
#define AllocAndLoadSceneBuffer target_0202b26c
#define FreeSaveDataBuffer target_0202b2c0
#define LoadSaveRecordToBuffer target_0202be60
#define CopyObjectFrameTileRegion target_0202cfec
#define LookupModeTableA target_0202d284
#define IsValidArchiveHeader target_0202da58
#define ClearScriptSceneData target_0202e7e4
#define ClearBackgroundBuffer target_0202ea58
#define ClearSceneFlagIfAllowed target_0202ed64
#define AppendAnimationFrame target_0202eed8
#define ClearMicrogameScriptData target_020302c0
#define ClearAllGameObjects target_020302ec
#define ClearGameObject target_02030328
#define ClearObjectAnimationEntry target_0203039c
#define RemoveObjectAnimationFrame target_02030404
#define InitBothTrackEntries target_020304f0
#define ClearObjectRule target_02030520
#define ClearAllObjectRules target_0203064c
#define ResetAllMicrogameObjects target_02030688
#define RemoveRuleActionChecked target_020306b0
#define ResetAllMicrogameSlots target_0203075c
#define SetObjectOrder target_020315fc
#define GetScriptVariableSlot target_02048db8
#define ResetScriptSceneActionGlobals target_0204c464
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define ResolveScriptVariableOperandU16 target_0204c790
#define ResolveScriptVariableOperandS16 target_0204c84c
#define ResolveScriptVariableOperandS8 target_0204d2f8
#define ResolveScriptVariableOperandS8B target_0204d3b4
#define LoadSoundPatternPreview target_021ebe4c
#define SetSoundPanelButtonState target_021ebfc8
#define SetSoundEditorFlagAndControlVisibility target_021ebfec
#define InitScriptSubobject32BC target_021ec014
#define LoadGraphicsSlotFile_021f593c target_021f593c
#define LoadGraphicsSelectionFrames target_021f5a00
#define LoadGraphicsSelectionFrame target_021f5b10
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020ba054;
extern M2C_UNK target_020c28cc;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021c3d24;
extern M2C_UNK target_021cb860;
extern M2C_UNK target_021cc990;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 *target_021a2be8;
extern s32 *target_021cb850;
extern s32 LoadTwoResources();
extern s32 GetMessageString();
extern s32 AllocAndLoadSceneBuffer();
extern s32 FreeSaveDataBuffer();
extern s32 LoadSaveRecordToBuffer();
extern s32 CopyObjectFrameTileRegion();
extern s32 LookupModeTableA();
extern s32 IsValidArchiveHeader();
extern s32 ClearScriptSceneData();
extern s32 ClearBackgroundBuffer();
extern s32 ClearSceneFlagIfAllowed();
extern s32 AppendAnimationFrame();
extern s32 ClearMicrogameScriptData();
extern s32 ClearAllGameObjects();
extern s32 ClearGameObject();
extern s32 ClearObjectAnimationEntry();
extern s32 RemoveObjectAnimationFrame();
extern s32 InitBothTrackEntries();
extern s32 ClearObjectRule();
extern s32 ClearAllObjectRules();
extern s32 ResetAllMicrogameObjects();
extern s32 RemoveRuleActionChecked();
extern s32 ResetAllMicrogameSlots();
extern s32 SetObjectOrder();
extern s32 SetMenuMessageTextExpanded();
extern s32 GetScriptVariableSlot();
extern s32 ResetScriptSceneActionGlobals();
extern s32 ReadScriptBoolean();
extern s32 ResolveScriptVariableOperandU8();
extern s32 ResolveScriptVariableOperandU16();
extern s32 ResolveScriptVariableOperandS16();
extern s32 ResolveScriptVariableOperandS32();
extern s32 ResolveScriptVariableOperandS8();
extern s32 ResolveScriptVariableOperandS8B();
extern s32 DynamicCast();
extern s32 target_020c0544;
extern s32 target_020c0b60;
extern s32 target_020c0b6c;
extern s32 target_020c165c;
extern s32 target_020c27c8;
extern s32 target_020c27f8;
extern s32 target_021a2b8c;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2ba0;
extern s32 target_021a2bac;
extern s32 target_021a2bb4;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c24;
extern s32 target_021a2c38;
extern s32 target_021a2c40;
extern s32 target_021a2c60;
extern s32 target_021a2c64;
extern s32 target_021a2c68;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c90;
extern s32 target_021a2c94;
extern s32 target_021a2ca0;
extern s32 target_021b5d24;
extern s32 LoadSoundPatternPreview();
extern s32 SetSoundPanelButtonState();
extern s32 SetSoundEditorFlagAndControlVisibility();
extern s32 InitScriptSubobject32BC();
extern s32 LoadGraphicsSlotFile_021f593c();
extern s32 LoadGraphicsSelectionFrames();
extern s32 LoadGraphicsSelectionFrame();
extern s8 target_020c0b54;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b63;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
extern s8 target_021a2b75;
extern u32 target_021cc998;
extern u32 target_021cc99c;
extern u8 *target_021a2c50;
extern u8 target_021a2d5f;
extern u8 target_021b5d6c;
extern u8 target_021b5e24;


s32 GetScriptObjectMessage(void **arg0)
{
  s32 sp0;
  s32 *var_r4;
  var_r4 = *((s32 **) (((u8 *) arg0) + 8));
  if (var_r4 != 0)
  {
    var_r4 = (s32 *) DynamicCast(var_r4, &target_020c0544, &target_020c165c, -1);
  }
  if (var_r4 == 0)
  {
    return 1;
  }
  sp0 = 0;
  ResolveScriptVariableOperandS32(arg0, &sp0, &target_021cc99c);
  if (sp0 != (-1))
  {
    if ((*((u8 *) (((u8 *) arg0) + 0xD5))) == 0)
    {
      *((u8 *) (((u8 *) arg0) + 0xD5)) = 1U;
      SetMenuMessageTextExpanded((s32) (((void *) var_r4) + 0x23E8), (s32) GetMessageString((s32) (&target_021a2760), sp0));
    }
    if ((((u32) ((*((u8 *) (((u8 *) var_r4) + 0x24B4))) << 0x1D)) >> 0x1F) == 0)
    {
      return 0;
    }
  }
  *((u8 *) (((u8 *) arg0) + 0xD5)) = 0U;
  return 0;
  return 0;
  *((u8 *) (((u8 *) arg0) + 0xD5)) = 0U;
}



