/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSoundEditorScene ov018_021e0aec_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructSoundEditorScene_021e0fa0 ov018_021e0fa0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBufferC target_02008c44
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidget_020129c0 target_020129c0
#define FreeImageBufferB target_02012b0c
#define DestructMicInput target_02018530
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestructSoundTransferPanel target_021f7da0
#define DestructWidget_02012968 target_02012968
#define DestructSceneControlBaseMembers target_0203553c
#define DestructInstrumentPickerPanel target_021e0a34
#define ReleaseSoundEditorResources_021e47a4 target_021e47a4
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

M2C_UNK ** DestructWidgetList_02011b80(void *);
M2C_UNK ** DestructWidgetList_02012908(void *);
M2C_UNK ** FreeImageBufferB(void *);
M2C_UNK ** DestructMicInput(void *);
M2C_UNK ** DestroySceneObject(void *);
M2C_UNK ** DestructTextPanel(void *);
M2C_UNK ** DestructSoundTransferPanel(void *);
extern M2C_UNK target_02207d8c;
extern M2C_UNK target_02207f6c;
extern M2C_UNK target_02207fcc;
extern M2C_UNK target_0220803c;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_02012968(void *);
s32 DestructWidget_020129c0(void *);
void * DestructImageBufferC(void *);
void * DestructSceneControlBaseMembers(void *, void *);
void * DestructInstrumentPickerPanel(void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseSoundEditorResources_021e47a4(void *);

/* Destructor of the note editor: sets the three vtables back, releases the
 * editor's resources and destroys every member in reverse order of
 * construction. The member list is the source of the NoteEditor layout in
 * wwdiy/music_editor.h. The +0x24 offsets name the member at +0x24 of the
 * list controls, which the destructor frees on its own. */
NoteEditor *DestructSoundEditorScene(NoteEditor *editor) {
    editor->vtable = &target_02207f6c;
    editor->vtable30548 = &target_0220803c;
    editor->vtable38 = &target_02207fcc;
    ReleaseSoundEditorResources_021e47a4(editor);
    DestructSoundTransferPanel(&editor->generator);
    DestructMicInput(editor->micInput);
    FreeImageBufferB(editor->imageBuffer);
    DestructInstrumentPickerPanel(&editor->picker);
    DestroySoundHandle(&editor->trackSounds[MUSIC_RHYTHM_TRACK]);
    DestroyArray(editor->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestroySoundHandle);
    DestroySoundHandle(&editor->sound23484);
    DestroySoundHandle(&editor->soundEffects);
    DestructTextPanel(editor->textPanel);
    DestructWidget_02012898(&editor->widget23000);
    DestroySceneObject(editor->sceneObject);
    DestroySoundHandle(&editor->sound22BF4);
    DestroyMemberAt20(editor->listControl22B34 + 0x24);
    DestroyArray(editor->widgets221EC, 6, 0x18C, DestructWidget_02012968);
    DestructWidget_02012898(&editor->widget2207C);
    DestructWidget_02012898(&editor->widget21F0C);
    DestructWidget_02012898(&editor->widget21D9C);
    DestroySoundHandle(&editor->sound21D94);
    DestroyMemberAt20(editor->listControl21CD4 + 0x24);
    DestroySoundHandle(&editor->sound21CCC);
    DestroyMemberAt20(editor->listControl21C0C + 0x24);
    DestroyArray(editor->widgets2108C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list20FB4);
    DestroyArray(editor->widgets20434, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list2035C);
    DestroyArray(editor->widgets1F4FC, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1F424);
    DestroyArray(editor->keys, 0x19, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->keyList);
    DestroyArray(editor->drumIcons, 0xE, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->drumIconList);
    DestroyArray(editor->widgets1AC04, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1AB2C);
    DestroyArray(editor->widgets1A84C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1A774);
    DestroyArray(editor->widgets1A494, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1A3BC);
    DestroyArray(editor->widgets175BC, 0x20, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list174E4);
    DestroyArray(editor->beatWidgets, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->beatList);
    DestroyArray(editor->noteSprites, 0x80, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->noteSpriteList);
    DestroyArray(editor->widgets6214, 0x36, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list613C);
    DestroyArray(editor->widgets5E5C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list5D84);
    DestroyArray(editor->widgets5374, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list529C);
    DestroyArray(editor->panelWidgets, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->panelList);
    DestroyArray(editor->widgets44D4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list43FC);
    DestroyArray(editor->widgets314C, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list3074);
    DestroyArray(editor->buttons2D8C, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(&editor->group2CA4);
    DestroyArray(editor->toolButtons, 4, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(&editor->toolGroup);
    DestructImageBufferC(&editor->images[12]);
    DestructImageBufferC(&editor->images[11]);
    DestructImageBufferC(&editor->images[10]);
    DestructImageBufferC(&editor->images[9]);
    DestructImageBufferC(&editor->images[8]);
    DestructImageBufferC(&editor->images[7]);
    DestructImageBufferC(&editor->images[6]);
    DestructImageBufferC(&editor->images[5]);
    DestructImageBufferC(&editor->images[4]);
    DestructImageBufferC(&editor->images[3]);
    DestructImageBufferC(&editor->images[2]);
    DestructImageBufferC(&editor->images[1]);
    DestructImageBufferC(&editor->images[0]);
    DestructSceneControlBaseMembers(editor, &target_02207d8c);
    return editor;
}

/* The same, followed by OperatorDelete: the deleting destructor. */
NoteEditor *DeletingDestructSoundEditorScene_021e0fa0(NoteEditor *editor) {
    editor->vtable = &target_02207f6c;
    editor->vtable30548 = &target_0220803c;
    editor->vtable38 = &target_02207fcc;
    ReleaseSoundEditorResources_021e47a4(editor);
    DestructSoundTransferPanel(&editor->generator);
    DestructMicInput(editor->micInput);
    FreeImageBufferB(editor->imageBuffer);
    DestructInstrumentPickerPanel(&editor->picker);
    DestroySoundHandle(&editor->trackSounds[MUSIC_RHYTHM_TRACK]);
    DestroyArray(editor->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestroySoundHandle);
    DestroySoundHandle(&editor->sound23484);
    DestroySoundHandle(&editor->soundEffects);
    DestructTextPanel(editor->textPanel);
    DestructWidget_02012898(&editor->widget23000);
    DestroySceneObject(editor->sceneObject);
    DestroySoundHandle(&editor->sound22BF4);
    DestroyMemberAt20(editor->listControl22B34 + 0x24);
    DestroyArray(editor->widgets221EC, 6, 0x18C, DestructWidget_02012968);
    DestructWidget_02012898(&editor->widget2207C);
    DestructWidget_02012898(&editor->widget21F0C);
    DestructWidget_02012898(&editor->widget21D9C);
    DestroySoundHandle(&editor->sound21D94);
    DestroyMemberAt20(editor->listControl21CD4 + 0x24);
    DestroySoundHandle(&editor->sound21CCC);
    DestroyMemberAt20(editor->listControl21C0C + 0x24);
    DestroyArray(editor->widgets2108C, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list20FB4);
    DestroyArray(editor->widgets20434, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list2035C);
    DestroyArray(editor->widgets1F4FC, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1F424);
    DestroyArray(editor->keys, 0x19, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->keyList);
    DestroyArray(editor->drumIcons, 0xE, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->drumIconList);
    DestroyArray(editor->widgets1AC04, 0xA, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1AB2C);
    DestroyArray(editor->widgets1A84C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1A774);
    DestroyArray(editor->widgets1A494, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list1A3BC);
    DestroyArray(editor->widgets175BC, 0x20, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list174E4);
    DestroyArray(editor->beatWidgets, 8, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->beatList);
    DestroyArray(editor->noteSprites, 0x80, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->noteSpriteList);
    DestroyArray(editor->widgets6214, 0x36, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list613C);
    DestroyArray(editor->widgets5E5C, 2, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list5D84);
    DestroyArray(editor->widgets5374, 7, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list529C);
    DestroyArray(editor->panelWidgets, 5, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->panelList);
    DestroyArray(editor->widgets44D4, 4, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list43FC);
    DestroyArray(editor->widgets314C, 0xD, 0x170, DestructWidget_02012898);
    DestructWidgetList_02012908(&editor->list3074);
    DestroyArray(editor->buttons2D8C, 2, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(&editor->group2CA4);
    DestroyArray(editor->toolButtons, 4, 0x174, DestructWidget_020129c0);
    DestructWidgetList_02011b80(&editor->toolGroup);
    DestructImageBufferC(&editor->images[12]);
    DestructImageBufferC(&editor->images[11]);
    DestructImageBufferC(&editor->images[10]);
    DestructImageBufferC(&editor->images[9]);
    DestructImageBufferC(&editor->images[8]);
    DestructImageBufferC(&editor->images[7]);
    DestructImageBufferC(&editor->images[6]);
    DestructImageBufferC(&editor->images[5]);
    DestructImageBufferC(&editor->images[4]);
    DestructImageBufferC(&editor->images[3]);
    DestructImageBufferC(&editor->images[2]);
    DestructImageBufferC(&editor->images[1]);
    DestructImageBufferC(&editor->images[0]);
    DestructSceneControlBaseMembers(editor, &target_02207d8c);
    OperatorDelete_02002878(editor);
    return editor;
}

