/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSoundEditorScene ov018_021e0aec_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructSoundEditorScene_021e0fa0 ov018_021e0fa0_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define DestructDisplayContainer target_02012908
#define DestructTilemap target_02008c44
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define DestructDisplayContainerBase target_02011b80
#define DestructDisplayButton target_020129c0
#define DestructBitmapData target_02012b0c
#define DestructMicInput target_02018530
#define DestructMask target_02045da8
#define DestructEventProc target_02046c20
#define DestructSongGenerator target_021f7da0
#define gNoteEditorVtable target_02207f6c
#define vtable_CGTSEditor target_02207fcc
#define vtable_CGTSEditor_0220803c target_0220803c
#define DestructSpriteEx2 target_02012968
#define DestructSceneBase target_0203553c
#define DestructInstrumentPicker target_021e0a34
#define ReleaseSoundEditorResources_021e47a4 target_021e47a4
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void ** DestructDisplayContainerBase(void *);
void ** DestructDisplayContainer(void *);
void ** DestructBitmapData(void *);
void ** DestructMicInput(void *);
void ** DestructMask(void *);
void ** DestructEventProc(void *);
void ** DestructSongGenerator(void *);
extern u8 target_02207d8c[];
extern u8 gNoteEditorVtable[];
extern u8 vtable_CGTSEditor[];
extern u8 vtable_CGTSEditor_0220803c[];
s32 DestructSoundPlayer(void *);
s32 DestructMotion(void *);
s32 DestructSprite(void *);
s32 DestructSpriteEx2(void *);
s32 DestructDisplayButton(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void * DestructInstrumentPicker(void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
void ReleaseSoundEditorResources_021e47a4(void *);

/* Destructor of the note editor: sets the three vtables back, releases the
 * editor's resources and destroys every member in reverse order of
 * construction. The member list is the source of the NoteEditor layout in
 * wwdiy/music_editor.h. The +0x24 offsets name the member at +0x24 of the
 * list controls, which the destructor frees on its own. */
NoteEditor *DestructSoundEditorScene(NoteEditor *editor) {
    editor->vtable = gNoteEditorVtable;
    editor->vtable30548 = vtable_CGTSEditor_0220803c;
    editor->vtable38 = vtable_CGTSEditor;
    ReleaseSoundEditorResources_021e47a4(editor);
    DestructSongGenerator(&editor->generator);
    DestructMicInput(editor->micInput);
    DestructBitmapData(editor->imageBuffer);
    DestructInstrumentPicker(&editor->picker);
    DestructSoundPlayer(&editor->trackSounds[MUSIC_RHYTHM_TRACK]);
    __cxa_vec_cleanup(editor->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestructSoundPlayer);
    DestructSoundPlayer(&editor->sound23484);
    DestructSoundPlayer(&editor->soundEffects);
    DestructEventProc(editor->textPanel);
    DestructSprite(&editor->widget23000);
    DestructMask(editor->sceneObject);
    DestructSoundPlayer(&editor->sound22BF4);
    DestructMotion(editor->listControl22B34 + 0x24);
    __cxa_vec_cleanup(editor->particles, 6, 0x18C, DestructSpriteEx2);
    DestructSprite(&editor->widget2207C);
    DestructSprite(&editor->widget21F0C);
    DestructSprite(&editor->noteLabel);
    DestructSoundPlayer(&editor->sound21D94);
    DestructMotion(editor->listControl21CD4 + 0x24);
    DestructSoundPlayer(&editor->sound21CCC);
    DestructMotion(editor->listControl21C0C + 0x24);
    __cxa_vec_cleanup(editor->panPicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->panPickerList);
    __cxa_vec_cleanup(editor->volumePicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->volumePickerList);
    __cxa_vec_cleanup(editor->flyingNotes, 0xA, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->flyingNotesList);
    __cxa_vec_cleanup(editor->keys, 0x19, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->keyList);
    __cxa_vec_cleanup(editor->drumIcons, 0xE, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->drumIconList);
    __cxa_vec_cleanup(editor->widgets1AC04, 0xA, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list1AB2C);
    __cxa_vec_cleanup(editor->widgets1A84C, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list1A774);
    __cxa_vec_cleanup(editor->widgets1A494, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list1A3BC);
    __cxa_vec_cleanup(editor->widgets175BC, 0x20, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list174E4);
    __cxa_vec_cleanup(editor->beatWidgets, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->beatList);
    __cxa_vec_cleanup(editor->noteSprites, 0x80, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->noteSpriteList);
    __cxa_vec_cleanup(editor->overview, 0x36, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->overviewList);
    __cxa_vec_cleanup(editor->widgets5E5C, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list5D84);
    __cxa_vec_cleanup(editor->widgets5374, 7, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list529C);
    __cxa_vec_cleanup(editor->panelWidgets, 5, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->panelList);
    __cxa_vec_cleanup(editor->widgets44D4, 4, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list43FC);
    __cxa_vec_cleanup(editor->widgets314C, 0xD, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list3074);
    __cxa_vec_cleanup(editor->buttons2D8C, 2, 0x174, DestructDisplayButton);
    DestructDisplayContainerBase(&editor->group2CA4);
    __cxa_vec_cleanup(editor->toolButtons, 4, 0x174, DestructDisplayButton);
    DestructDisplayContainerBase(&editor->toolGroup);
    DestructTilemap(&editor->images[12]);
    DestructTilemap(&editor->images[11]);
    DestructTilemap(&editor->images[10]);
    DestructTilemap(&editor->images[9]);
    DestructTilemap(&editor->images[8]);
    DestructTilemap(&editor->images[7]);
    DestructTilemap(&editor->images[6]);
    DestructTilemap(&editor->images[5]);
    DestructTilemap(&editor->images[4]);
    DestructTilemap(&editor->images[3]);
    DestructTilemap(&editor->images[2]);
    DestructTilemap(&editor->images[1]);
    DestructTilemap(&editor->images[0]);
    DestructSceneBase(editor, target_02207d8c);
    return editor;
}

/* The same, followed by OperatorDelete: the deleting destructor. */
NoteEditor *DeletingDestructSoundEditorScene_021e0fa0(NoteEditor *editor) {
    editor->vtable = gNoteEditorVtable;
    editor->vtable30548 = vtable_CGTSEditor_0220803c;
    editor->vtable38 = vtable_CGTSEditor;
    ReleaseSoundEditorResources_021e47a4(editor);
    DestructSongGenerator(&editor->generator);
    DestructMicInput(editor->micInput);
    DestructBitmapData(editor->imageBuffer);
    DestructInstrumentPicker(&editor->picker);
    DestructSoundPlayer(&editor->trackSounds[MUSIC_RHYTHM_TRACK]);
    __cxa_vec_cleanup(editor->trackSounds, MUSIC_MELODIC_TRACKS, 8, DestructSoundPlayer);
    DestructSoundPlayer(&editor->sound23484);
    DestructSoundPlayer(&editor->soundEffects);
    DestructEventProc(editor->textPanel);
    DestructSprite(&editor->widget23000);
    DestructMask(editor->sceneObject);
    DestructSoundPlayer(&editor->sound22BF4);
    DestructMotion(editor->listControl22B34 + 0x24);
    __cxa_vec_cleanup(editor->particles, 6, 0x18C, DestructSpriteEx2);
    DestructSprite(&editor->widget2207C);
    DestructSprite(&editor->widget21F0C);
    DestructSprite(&editor->noteLabel);
    DestructSoundPlayer(&editor->sound21D94);
    DestructMotion(editor->listControl21CD4 + 0x24);
    DestructSoundPlayer(&editor->sound21CCC);
    DestructMotion(editor->listControl21C0C + 0x24);
    __cxa_vec_cleanup(editor->panPicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->panPickerList);
    __cxa_vec_cleanup(editor->volumePicker, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->volumePickerList);
    __cxa_vec_cleanup(editor->flyingNotes, 0xA, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->flyingNotesList);
    __cxa_vec_cleanup(editor->keys, 0x19, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->keyList);
    __cxa_vec_cleanup(editor->drumIcons, 0xE, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->drumIconList);
    __cxa_vec_cleanup(editor->widgets1AC04, 0xA, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list1AB2C);
    __cxa_vec_cleanup(editor->widgets1A84C, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list1A774);
    __cxa_vec_cleanup(editor->widgets1A494, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list1A3BC);
    __cxa_vec_cleanup(editor->widgets175BC, 0x20, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list174E4);
    __cxa_vec_cleanup(editor->beatWidgets, 8, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->beatList);
    __cxa_vec_cleanup(editor->noteSprites, 0x80, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->noteSpriteList);
    __cxa_vec_cleanup(editor->overview, 0x36, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->overviewList);
    __cxa_vec_cleanup(editor->widgets5E5C, 2, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list5D84);
    __cxa_vec_cleanup(editor->widgets5374, 7, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list529C);
    __cxa_vec_cleanup(editor->panelWidgets, 5, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->panelList);
    __cxa_vec_cleanup(editor->widgets44D4, 4, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list43FC);
    __cxa_vec_cleanup(editor->widgets314C, 0xD, 0x170, DestructSprite);
    DestructDisplayContainer(&editor->list3074);
    __cxa_vec_cleanup(editor->buttons2D8C, 2, 0x174, DestructDisplayButton);
    DestructDisplayContainerBase(&editor->group2CA4);
    __cxa_vec_cleanup(editor->toolButtons, 4, 0x174, DestructDisplayButton);
    DestructDisplayContainerBase(&editor->toolGroup);
    DestructTilemap(&editor->images[12]);
    DestructTilemap(&editor->images[11]);
    DestructTilemap(&editor->images[10]);
    DestructTilemap(&editor->images[9]);
    DestructTilemap(&editor->images[8]);
    DestructTilemap(&editor->images[7]);
    DestructTilemap(&editor->images[6]);
    DestructTilemap(&editor->images[5]);
    DestructTilemap(&editor->images[4]);
    DestructTilemap(&editor->images[3]);
    DestructTilemap(&editor->images[2]);
    DestructTilemap(&editor->images[1]);
    DestructTilemap(&editor->images[0]);
    DestructSceneBase(editor, target_02207d8c);
    OperatorDelete_02002878(editor);
    return editor;
}

