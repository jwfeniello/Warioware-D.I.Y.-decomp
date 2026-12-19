/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameEditorScene_021df03c ov019_021df03c_usa_global_method
#define __cxa_vec_cleanup target_020b6020_a4
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908_a1
#define DestructTilemap target_02008c44_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructDisplaySprite target_0203237c_a1
#define DestructSoundPlayer target_02005b70_a1
#define FreeHeapLocked target_0200274c_a1
#define DestructMotion target_0200cd04_a1
#define DestructBitmapData target_02012b0c_a1
#define DestructMicrogameDisplay target_02033344_a1
#define gMessageBank target_021a2760
#define gMicrogameEditorVtable target_0220c104
#define vtable_CGTCEditor target_0220c164
#define vtable_CGTCEditor_0220c1d4 target_0220c1d4
#define FreeTextStringBuffer target_0200c05c_a1
#define DestructEventProc target_02046c20_a1
#define DestructSceneBase target_0203553c_a2
#define DestructMask target_02045da8_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#include "wwdiy/microgame_editor.h"

/* The destructors called below. The non-void return types are kept:
 * declaring those functions void compiles differently (the literal loads
 * are scheduled in another order). */
/* Declared in an extern "C" block, not one by one: the port build drops
 * extern declarations of the arity aliases (target_..._aN) up to their
 * first parenthesis, so the block starts with the vtables. __cxa_vec_cleanup
 * takes the element destructor through `...`: the destructors have
 * different types, which a native C++ compiler does not convert to one
 * parameter type. */
extern "C" {
    /* The scene base's vtable and the editor's three vtables. */
    extern u8 target_0220be54[];
    extern u8 gMicrogameEditorVtable[];
    extern u8 vtable_CGTCEditor[];
    extern u8 vtable_CGTCEditor_0220c1d4[];
    void ** DestructDisplayContainer(void *);
    void target_01ff9ca0_a1(void *);   /* destroys the runtime (proposed DestructMicrogameRuntime) */
    s32 FreeHeapLocked(s32);
    void DestructSoundPlayer(void *);
    s32 FreeTextStringBuffer(void *);
    s32 DestructMotion(void *);
    s32 DestructSprite(void *);
    s32 target_02012898_a1(void *);          /* DestructSprite, called directly */
    s32 target_0203237c(void *);                /* DestructDisplaySprite, passed as a pointer */
    s32 DestructDisplaySprite(void *);
    void target_01ff81fc(void *);              /* DestructImageBuffer, passed as a pointer */
    void DestructImageBuffer(void *);
    void target_0200794c_a1(void *);          /* destroys a palette (proposed DestructPalette) */
    u32 * DestructTilemap(void *);
    u32 * DestructBitmapData(void *);
    u32 * DestructEventProc(void *);
    u8 * DestructMicrogameDisplay(void *);
    void * DestructSceneBase(void *, void *);
    void ** DestructMask(void *);
    void __cxa_vec_cleanup(void *array, s32 count, s32 size, ...);
}

/* The message bank. Method 0200c390 probably unloads a message group: the
 * option captions are messages 0x15xxxx (DrawEditorOptionCaption). */
struct Object_021a2760 {
    void method_0200c390(s32);
};
extern "C" Object_021a2760 gMessageBank;

/* The editor scene's destructor: puts back the editor's three vtables,
 * frees the four heap blocks in words24C8, unloads message groups 0x14
 * and 0x15, destroys every member in the reverse order of the constructor
 * (021de4e0) and ends with the scene base (vtable data_0220be54).
 * listControl and widget7CA0 are destroyed through two parts each: a
 * member at +0x24 (DestructMotion) and a sound handle at +0xC0.
 * Returns the editor. */
extern "C" MicrogameEditor *DestructMicrogameEditorScene_021df03c(MicrogameEditor *editor)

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
  target_01ff9ca0_a1(&editor->runtime);
  DestructBitmapData(editor->canvas2B8F8);
  DestructBitmapData(editor->canvas2B878);
  DestructEventProc(editor->promptSprite);
  target_02012898_a1(&editor->control2B2B4);
  DestructSoundPlayer(&editor->listControl[0xC0]);
  DestructMotion(&editor->listControl[0x24]);
  DestructMask(editor->textWidget);
  __cxa_vec_cleanup(editor->confetti, 40, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->confettiPanel);
  __cxa_vec_cleanup(editor->controls25E00, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  __cxa_vec_cleanup(editor->controls24870, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  __cxa_vec_cleanup(editor->controls232E0, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  __cxa_vec_cleanup(editor->controls23000, 2, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel22F28);
  __cxa_vec_cleanup(&editor->control22DB8, 1, sizeof(EditorControl), DestructSprite);
  __cxa_vec_cleanup(editor->controls21828, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel21750);
  DestructDisplayContainer(&editor->panel21678);
  DestructDisplayContainer(&editor->confirmPanel);
  __cxa_vec_cleanup(editor->confirmRowMarkers, 2, sizeof(EditorControl), DestructSprite);
  __cxa_vec_cleanup(editor->speedButtons, 6, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->speedPanel);
  __cxa_vec_cleanup(editor->directionButtons, 11, sizeof(EditorControl), DestructSprite);
  DestructDisplaySprite(&editor->sprite1F860);
  DestructDisplayContainer(&editor->directionPanel);
  __cxa_vec_cleanup(&editor->areaControl, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->areaPanel);
  DestructDisplaySprite(&editor->referenceSprite);
  DestructDisplaySprite(&editor->positionSprite);
  __cxa_vec_cleanup(editor->positionControls, 3, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->positionPanel);
  __cxa_vec_cleanup(editor->rangeEndCounterControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rangeEndCounter);
  __cxa_vec_cleanup(editor->rangeStartCounterControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rangeStartCounter);
  __cxa_vec_cleanup(editor->timeRangeControls, 6, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->timeRangePanel);
  __cxa_vec_cleanup(editor->timeCounterControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->timeCounter);
  __cxa_vec_cleanup(editor->timeControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->timePanel);
  __cxa_vec_cleanup(editor->artPlaybackButtons, 10, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->artPlaybackPanel);
  __cxa_vec_cleanup(editor->artButtons, 33, sizeof(EditorControl), DestructSprite);
  __cxa_vec_cleanup(editor->artSlotPreviews, 4, sizeof(EditorSprite), target_0203237c);
  DestructDisplayContainer(&editor->artPanel);
  __cxa_vec_cleanup(editor->rowButtons, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rowPanel);
  __cxa_vec_cleanup(editor->optionButtons, 11, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->optionPanel);
  __cxa_vec_cleanup(editor->ruleItemButtons, 13, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->ruleItemPanel);
  __cxa_vec_cleanup(editor->ruleButtons, 8, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->rulePanel);
  __cxa_vec_cleanup(editor->listControlsB, 22, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->listPanelB);
  __cxa_vec_cleanup(editor->listControlsA, 7, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->listPanelA);
  __cxa_vec_cleanup(&editor->control11B10, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel11A38);
  __cxa_vec_cleanup(&editor->control118C8, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel117F0);
  __cxa_vec_cleanup(editor->exampleControls, 5, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->examplePanel);
  DestructDisplaySprite(&editor->sprite10ED0);
  __cxa_vec_cleanup(editor->controlsFF00, 11, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelFE28);
  DestructDisplaySprite(&editor->spriteFD10);
  __cxa_vec_cleanup(editor->controlsF8C0, 3, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelF7E8);
  DestructDisplaySprite(&editor->spriteF6D0);
  DestructDisplaySprite(&editor->spriteF5B8);
  __cxa_vec_cleanup(&editor->controlF448, 1, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelF370);
  __cxa_vec_cleanup(editor->controlsEDB0, 4, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panelECD8);
  DestructDisplayContainer(&editor->previewPanel);
  DestructDisplaySprite(&editor->artPreview);
  __cxa_vec_cleanup(editor->objectInfoControls, 12, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->objectInfoPanel);
  __cxa_vec_cleanup(editor->objectButtons, 32, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->objectPanel);
  __cxa_vec_cleanup(editor->controls9468, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  __cxa_vec_cleanup(editor->controls7ED8, EDITOR_OBJECTS, sizeof(EditorControl), DestructSprite);
  target_02012898_a1(&editor->control7D68);
  DestructSoundPlayer(&editor->widget7CA0[0xC0]);
  DestructMotion(&editor->widget7CA0[0x24]);
  DestructDisplayContainer(&editor->firstTabPanel);
  __cxa_vec_cleanup(editor->controls78E8, 2, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel7810);
  __cxa_vec_cleanup(editor->topBarButtons, 6, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->topBar);
  __cxa_vec_cleanup(editor->controls6488, 7, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel63B0);
  __cxa_vec_cleanup(editor->controls56C0, 9, sizeof(EditorControl), DestructSprite);
  DestructDisplayContainer(&editor->panel55E8);
  __cxa_vec_cleanup(editor->controls2AC8, 30, sizeof(EditorControl), DestructSprite);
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
  __cxa_vec_cleanup(editor->objectImages, EDITOR_OBJECTS, sizeof(CanvasSurface), target_01ff81fc);
  DestructImageBuffer(editor->images[5]);
  DestructImageBuffer(editor->images[4]);
  DestructImageBuffer(editor->images[3]);
  DestructImageBuffer(editor->images[2]);
  DestructImageBuffer(editor->images[1]);
  DestructImageBuffer(editor->images[0]);
  target_0200794c_a1(editor->palettes[1]);
  target_0200794c_a1(editor->palettes[0]);
  DestructSceneBase(editor, target_0220be54);
  return editor;
}

