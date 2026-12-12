/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameEditorScene_021df03c ov019_021df03c_usa_global_method
#define DestroyArray target_020b6020_a4
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908_a1
#define DestructImageBufferC target_02008c44_a1
#define DestructImageBuffer target_01ff81fc_a1
#define DestructWidgetParts_0203237c target_0203237c_a1
#define DestroySoundHandle target_02005b70_a1
#define FreeHeapLocked target_0200274c_a1
#define DestroyMemberAt20 target_0200cd04_a1
#define FreeImageBufferB target_02012b0c_a1
#define DestructMicrogameDisplay target_02033344_a1
#define gMessageBank target_021a2760
#define FreeTextStringBuffer target_0200c05c_a1
#define DestructTextPanel target_02046c20_a1
#define DestructSceneBase target_0203553c_a2
#define DestroySceneObject target_02045da8_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#include "wwdiy/microgame_editor.h"

/* The destructors called below. The non-void return types are kept:
 * declaring those functions void compiles differently (the literal loads
 * are scheduled in another order). */
/* Declared in an extern "C" block, not one by one: the port build drops
 * extern declarations of the arity aliases (target_..._aN) up to their
 * first parenthesis, so the block starts with the vtables. DestroyArray
 * takes the element destructor through `...`: the destructors have
 * different types, which a native C++ compiler does not convert to one
 * parameter type. */
extern "C" {
    /* The scene base's vtable and the editor's three vtables. */
    extern u8 target_0220be54[];
    extern u8 target_0220c104[];
    extern u8 target_0220c164[];
    extern u8 target_0220c1d4[];
    M2C_UNK ** DestructWidgetList_02012908(void *);
    void target_01ff9ca0_a1(void *);   /* destroys the runtime (proposed DestructMicrogameRuntime) */
    s32 FreeHeapLocked(s32);
    void DestroySoundHandle(void *);
    s32 FreeTextStringBuffer(void *);
    s32 DestroyMemberAt20(void *);
    s32 DestructWidget_02012898(void *);
    s32 target_02012898_a1(void *);          /* DestructWidget_02012898, called directly */
    s32 target_0203237c(void *);                /* DestructWidgetParts_0203237c, passed as a pointer */
    s32 DestructWidgetParts_0203237c(void *);
    void target_01ff81fc(void *);              /* DestructImageBuffer, passed as a pointer */
    void DestructImageBuffer(void *);
    void target_0200794c_a1(void *);          /* destroys a palette (proposed DestructPaletteResource) */
    u32 * DestructImageBufferC(void *);
    u32 * FreeImageBufferB(void *);
    u32 * DestructTextPanel(void *);
    u8 * DestructMicrogameDisplay(void *);
    void * DestructSceneBase(void *, void *);
    void ** DestroySceneObject(void *);
    void DestroyArray(void *array, s32 count, s32 size, ...);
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
 * member at +0x24 (DestroyMemberAt20) and a sound handle at +0xC0.
 * Returns the editor. */
extern "C" MicrogameEditor *DestructMicrogameEditorScene_021df03c(MicrogameEditor *editor)

{
  editor->vtable = target_0220c104;
  editor->resourceVtable = target_0220c1d4;
  editor->control.vtable = target_0220c164;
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
  FreeImageBufferB(editor->canvas2B8F8);
  FreeImageBufferB(editor->canvas2B878);
  DestructTextPanel(editor->promptSprite);
  target_02012898_a1(&editor->control2B2B4);
  DestroySoundHandle(&editor->listControl[0xC0]);
  DestroyMemberAt20(&editor->listControl[0x24]);
  DestroySceneObject(editor->textWidget);
  DestroyArray(editor->controls27468, 40, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel27390);
  DestroyArray(editor->controls25E00, EDITOR_OBJECTS, sizeof(EditorControl), DestructWidget_02012898);
  DestroyArray(editor->controls24870, EDITOR_OBJECTS, sizeof(EditorControl), DestructWidget_02012898);
  DestroyArray(editor->controls232E0, EDITOR_OBJECTS, sizeof(EditorControl), DestructWidget_02012898);
  DestroyArray(editor->controls23000, 2, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel22F28);
  DestroyArray(&editor->control22DB8, 1, sizeof(EditorControl), DestructWidget_02012898);
  DestroyArray(editor->controls21828, EDITOR_OBJECTS, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel21750);
  DestructWidgetList_02012908(&editor->panel21678);
  DestructWidgetList_02012908(&editor->confirmPanel);
  DestroyArray(editor->confirmRowMarkers, 2, sizeof(EditorControl), DestructWidget_02012898);
  DestroyArray(editor->speedButtons, 6, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->speedPanel);
  DestroyArray(editor->directionButtons, 11, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetParts_0203237c(&editor->sprite1F860);
  DestructWidgetList_02012908(&editor->directionPanel);
  DestroyArray(&editor->areaControl, 1, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->areaPanel);
  DestructWidgetParts_0203237c(&editor->referenceSprite);
  DestructWidgetParts_0203237c(&editor->positionSprite);
  DestroyArray(editor->positionControls, 3, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->positionPanel);
  DestroyArray(editor->rangeEndCounterControls, 5, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->rangeEndCounter);
  DestroyArray(editor->rangeStartCounterControls, 5, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->rangeStartCounter);
  DestroyArray(editor->timeRangeControls, 6, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->timeRangePanel);
  DestroyArray(editor->timeCounterControls, 5, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->timeCounter);
  DestroyArray(editor->timeControls, 5, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->timePanel);
  DestroyArray(editor->artPlaybackButtons, 10, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->artPlaybackPanel);
  DestroyArray(editor->artButtons, 33, sizeof(EditorControl), DestructWidget_02012898);
  DestroyArray(editor->artSlotPreviews, 4, sizeof(EditorSprite), target_0203237c);
  DestructWidgetList_02012908(&editor->artPanel);
  DestroyArray(editor->rowButtons, 5, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->rowPanel);
  DestroyArray(editor->optionButtons, 11, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->optionPanel);
  DestroyArray(editor->ruleItemButtons, 13, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->ruleItemPanel);
  DestroyArray(editor->ruleButtons, 8, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->rulePanel);
  DestroyArray(editor->listControlsB, 22, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->listPanelB);
  DestroyArray(editor->listControlsA, 7, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->listPanelA);
  DestroyArray(&editor->control11B10, 1, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel11A38);
  DestroyArray(&editor->control118C8, 1, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel117F0);
  DestroyArray(editor->exampleControls, 5, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->examplePanel);
  DestructWidgetParts_0203237c(&editor->sprite10ED0);
  DestroyArray(editor->controlsFF00, 11, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panelFE28);
  DestructWidgetParts_0203237c(&editor->spriteFD10);
  DestroyArray(editor->controlsF8C0, 3, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panelF7E8);
  DestructWidgetParts_0203237c(&editor->spriteF6D0);
  DestructWidgetParts_0203237c(&editor->spriteF5B8);
  DestroyArray(&editor->controlF448, 1, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panelF370);
  DestroyArray(editor->controlsEDB0, 4, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panelECD8);
  DestructWidgetList_02012908(&editor->previewPanel);
  DestructWidgetParts_0203237c(&editor->artPreview);
  DestroyArray(editor->objectInfoControls, 12, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->objectInfoPanel);
  DestroyArray(editor->objectButtons, 32, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->objectPanel);
  DestroyArray(editor->controls9468, EDITOR_OBJECTS, sizeof(EditorControl), DestructWidget_02012898);
  DestroyArray(editor->controls7ED8, EDITOR_OBJECTS, sizeof(EditorControl), DestructWidget_02012898);
  target_02012898_a1(&editor->control7D68);
  DestroySoundHandle(&editor->widget7CA0[0xC0]);
  DestroyMemberAt20(&editor->widget7CA0[0x24]);
  DestructWidgetList_02012908(&editor->firstTabPanel);
  DestroyArray(editor->controls78E8, 2, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel7810);
  DestroyArray(editor->topBarButtons, 6, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->topBar);
  DestroyArray(editor->controls6488, 7, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel63B0);
  DestroyArray(editor->controls56C0, 9, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel55E8);
  DestroyArray(editor->controls2AC8, 30, sizeof(EditorControl), DestructWidget_02012898);
  DestructWidgetList_02012908(&editor->panel29F0);
  DestroySoundHandle(editor->sound29E8);
  DestroySoundHandle(editor->sound29E0);
  DestroySoundHandle(editor->soundEffects);
  DestructImageBufferC(editor->tilemaps[11]);
  DestructImageBufferC(editor->tilemaps[10]);
  DestructImageBufferC(editor->tilemaps[9]);
  DestructImageBufferC(editor->tilemaps[8]);
  DestructImageBufferC(editor->tilemaps[7]);
  DestructImageBufferC(editor->tilemaps[6]);
  DestructImageBufferC(editor->tilemaps[5]);
  DestructImageBufferC(editor->tilemaps[4]);
  DestructImageBufferC(editor->tilemaps[3]);
  DestructImageBufferC(editor->tilemaps[2]);
  DestructImageBufferC(editor->tilemaps[1]);
  DestructImageBufferC(editor->tilemaps[0]);
  DestructImageBuffer(editor->images2848[3]);
  DestructImageBuffer(editor->images2848[2]);
  DestructImageBuffer(editor->images2848[1]);
  DestructImageBuffer(editor->images2848[0]);
  DestroyArray(editor->objectImages, EDITOR_OBJECTS, sizeof(CanvasSurface), target_01ff81fc);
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

