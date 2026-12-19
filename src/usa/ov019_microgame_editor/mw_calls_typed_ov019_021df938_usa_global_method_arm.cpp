/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructMicrogameEditorScene_021df938 ov019_021df938_usa_global_method
#define DestructSprite target_02012898
#define DestroyArray target_020b6020
#define DestructDisplayContainer target_02012908
#define DestructTilemap target_02008c44
#define DestructImageBuffer target_01ff81fc
#define DestructDisplaySprite target_0203237c
#define DestructSoundPlayer target_02005b70
#define FreeHeapLocked target_0200274c
#define DestructBitmapData target_02012b0c
#define DestructMotion target_0200cd04
#define DestructMicrogameDisplay target_02033344
#define OperatorDelete_02002878 target_02002878
#define gMessageBank target_021a2760
#define DestructMask target_02045da8
#define DestructEventProc target_02046c20
#define gMicrogameEditorVtable target_0220c104
#define vtable_CGTCEditor target_0220c164
#define vtable_CGTCEditor_0220c1d4 target_0220c1d4
#define FreeTextStringBuffer target_0200c05c
#define DestructSceneBase target_0203553c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#include "wwdiy/microgame_editor.h"
/* target_0200794c destroys a palette and target_01ff9ca0 the
 * runtime here (proposed DestructPalette, DestructMicrogameRuntime). */
extern "C" void ** target_0200794c(...);
extern "C" void ** DestructDisplayContainer(...);
extern "C" void ** DestructBitmapData(...);
extern "C" void ** DestructMask(...);
extern "C" void ** DestructEventProc(...);
extern "C" s32 target_01ff9ca0(...);
extern "C" s32 DestructSoundPlayer(...);
extern "C" s32 DestructMotion(...);
extern "C" s32 DestructSprite(...);
extern "C" s32 DestructDisplaySprite(...);
/* The scene base's vtable and the editor's three vtables. */
extern "C" u8 target_0220be54[];
extern "C" u8 gMicrogameEditorVtable[];
extern "C" u8 vtable_CGTCEditor[];
extern "C" u8 vtable_CGTCEditor_0220c1d4[];
extern "C" void * DestructImageBuffer(...);
extern "C" void * DestructTilemap(...);
extern "C" void * FreeTextStringBuffer(...);
extern "C" void * DestructMicrogameDisplay(...);
extern "C" void * DestructSceneBase(...);
extern "C" void FreeHeapLocked(...);
extern "C" void OperatorDelete_02002878(...);
extern "C" void DestroyArray(...);

/* The message bank. Method 0200c390 (FreeResourceSlot) probably unloads a
 * message group: the option captions are messages 0x15xxxx
 * (DrawEditorOptionCaption). */
struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 gMessageBank;
/* The editor scene's deleting destructor: the same steps as
 * DestructMicrogameEditorScene_021df03c (put back the vtables, free the
 * words24C8 heap blocks, unload message groups 0x14 and 0x15, destroy every
 * member in reverse order of construction and then the scene base), then
 * frees the scene's memory (OperatorDelete_02002878). Returns the editor. */
extern "C" MicrogameEditor *DeletingDestructMicrogameEditorScene_021df938(MicrogameEditor *editor)

{
  editor->vtable = gMicrogameEditorVtable;
  editor->resourceVtable = vtable_CGTCEditor_0220c1d4;
  editor->control.vtable = vtable_CGTCEditor;
  if (editor->words24C8[0] != 0) {
    FreeHeapLocked(editor->words24C8[0]);
    editor->words24C8[0] = 0;
  }
  if (editor->words24C8[1] != 0) {
    FreeHeapLocked(editor->words24C8[1]);
    editor->words24C8[1] = 0;
  }
  if (editor->words24C8[2] != 0) {
    FreeHeapLocked(editor->words24C8[2]);
    editor->words24C8[2] = 0;
  }
  if (editor->words24C8[3] != 0) {
    FreeHeapLocked(editor->words24C8[3]);
    editor->words24C8[3] = 0;
  }
  gMessageBank.method_0200c390(0x14);
  gMessageBank.method_0200c390(0x15);
  FreeTextStringBuffer(editor->textBuffer);
  DestructMicrogameDisplay(&editor->ruleDisplay);
  DestructMicrogameDisplay(&editor->stageDisplay);
  target_01ff9ca0(&editor->runtime);
  DestructBitmapData(editor->canvas2B8F8);
  DestructBitmapData(editor->canvas2B878);
  DestructEventProc(editor->promptSprite);
  DestructSprite(&editor->control2B2B4);
  DestructSoundPlayer(&editor->listControl[0xC0]);
  DestructMotion(&editor->listControl[0x24]);
  DestructMask(editor->textWidget);
  DestroyArray(editor->confetti, 40, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->confettiPanel);
  DestroyArray(editor->controls25E00, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  DestroyArray(editor->controls24870, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  DestroyArray(editor->controls232E0, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  DestroyArray(editor->controls23000, 2, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel22F28);
  DestroyArray(&editor->control22DB8, 1, sizeof(EditorControl), DestructSprite);
  DestroyArray(editor->controls21828, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel21750);
  DestructDisplayContainer(&editor->panel21678);
  DestructDisplayContainer(&editor->confirmPanel);
  DestroyArray(editor->confirmRowMarkers, 2, sizeof(EditorControl), DestructSprite);
  DestroyArray(editor->speedButtons, 6, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->speedPanel);
  DestroyArray(editor->directionButtons, 11, sizeof(EditorControl), DestructSprite);
  DestructDisplaySprite(&editor->sprite1F860);
  DestructDisplayContainer(&editor->directionPanel);
  DestroyArray(&editor->areaControl, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->areaPanel);
  DestructDisplaySprite(&editor->referenceSprite);
  DestructDisplaySprite(&editor->positionSprite);
  DestroyArray(editor->positionControls, 3, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->positionPanel);
  DestroyArray(editor->rangeEndCounterControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rangeEndCounter);
  DestroyArray(editor->rangeStartCounterControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rangeStartCounter);
  DestroyArray(editor->timeRangeControls, 6, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->timeRangePanel);
  DestroyArray(editor->timeCounterControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->timeCounter);
  DestroyArray(editor->timeControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->timePanel);
  DestroyArray(editor->artPlaybackButtons, 10, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->artPlaybackPanel);
  DestroyArray(editor->artButtons, 33, sizeof(EditorControl), DestructSprite);
  DestroyArray(editor->artSlotPreviews, 4, sizeof(EditorSprite), DestructDisplaySprite);
  DestructDisplayContainer(&editor->artPanel);
  DestroyArray(editor->rowButtons, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rowPanel);
  DestroyArray(editor->optionButtons, 11, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->optionPanel);
  DestroyArray(editor->ruleItemButtons, 13, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->ruleItemPanel);
  DestroyArray(editor->ruleButtons, 8, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rulePanel);
  DestroyArray(editor->listControlsB, 22, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->listPanelB);
  DestroyArray(editor->listControlsA, 7, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->listPanelA);
  DestroyArray(&editor->control11B10, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel11A38);
  DestroyArray(&editor->control118C8, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel117F0);
  DestroyArray(editor->exampleControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->examplePanel);
  DestructDisplaySprite(&editor->sprite10ED0);
  DestroyArray(editor->controlsFF00, 11, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelFE28);
  DestructDisplaySprite(&editor->spriteFD10);
  DestroyArray(editor->controlsF8C0, 3, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelF7E8);
  DestructDisplaySprite(&editor->spriteF6D0);
  DestructDisplaySprite(&editor->spriteF5B8);
  DestroyArray(&editor->controlF448, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelF370);
  DestroyArray(editor->controlsEDB0, 4, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelECD8);
  DestructDisplayContainer(&editor->previewPanel);
  DestructDisplaySprite(&editor->artPreview);
  DestroyArray(editor->objectInfoControls, 12, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->objectInfoPanel);
  DestroyArray(editor->objectButtons, 32, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->objectPanel);
  DestroyArray(editor->controls9468, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  DestroyArray(editor->controls7ED8, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  DestructSprite(&editor->control7D68);
  DestructSoundPlayer(&editor->widget7CA0[0xC0]);
  DestructMotion(&editor->widget7CA0[0x24]);
  DestructDisplayContainer(&editor->firstTabPanel);
  DestroyArray(editor->controls78E8, 2, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel7810);
  DestroyArray(editor->topBarButtons, 6, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->topBar);
  DestroyArray(editor->controls6488, 7, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel63B0);
  DestroyArray(editor->controls56C0, 9, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel55E8);
  DestroyArray(editor->controls2AC8, 30, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel29F0);
  DestructSoundPlayer(editor->sound29E8);
  DestructSoundPlayer(editor->sound29E0);
  DestructSoundPlayer(editor->soundEffects);
  DestructTilemap(editor->tilemaps[11]);
  DestructTilemap(editor->tilemaps[10]);
  DestructTilemap(editor->tilemaps[9]);
  DestructTilemap(editor->tilemaps[8]);
  DestructTilemap(editor->tilemaps[7]);
  DestructTilemap(editor->tilemaps[6]);
  DestructTilemap(editor->tilemaps[5]);
  DestructTilemap(editor->tilemaps[4]);
  DestructTilemap(editor->tilemaps[3]);
  DestructTilemap(editor->tilemaps[2]);
  DestructTilemap(editor->tilemaps[1]);
  DestructTilemap(editor->tilemaps[0]);
  DestructImageBuffer(editor->images2848[3]);
  DestructImageBuffer(editor->images2848[2]);
  DestructImageBuffer(editor->images2848[1]);
  DestructImageBuffer(editor->images2848[0]);
  DestroyArray(editor->objectImages, EDITOR_OBJECTS, sizeof(CanvasSurface), DestructImageBuffer);
  DestructImageBuffer(editor->images[5]);
  DestructImageBuffer(editor->images[4]);
  DestructImageBuffer(editor->images[3]);
  DestructImageBuffer(editor->images[2]);
  DestructImageBuffer(editor->images[1]);
  DestructImageBuffer(editor->images[0]);
  target_0200794c(editor->palettes[1]);
  target_0200794c(editor->palettes[0]);
  DestructSceneBase(editor, target_0220be54);
  OperatorDelete_02002878(editor);
  return editor;
}

