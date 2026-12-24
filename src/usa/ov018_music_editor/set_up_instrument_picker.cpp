#include "wwdiy/music_editor.h"
#include "wwdiy/display.h"
typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern u8 gMusicEditorFolder[];
extern u8 str_GTSEOTone0_NCGR_P[];
extern u8 str_GTSEOTone1_NCGR_P[];
/* The layout records of widgets458 and widgets3EB0. */
extern const DisplayLayout gMelodicPageLayout[];
extern const DisplayLayout gRhythmPageLayout[];
/* The note slot of each of the 12 piano keys, widgets458[23]-[34]
 * (PreviewInstrumentKeyNote plays it). */
extern const u8 gPickerKeyNotes[];
extern MusicCallback gNoteEditorCallbacks[];
void SetRomDirectory(void *folder);
void InitCanvasSurface(void *, int width, int height);
void LoadCanvasCharFileWithFormat(void *, void *name, int, int);
void SetSpriteAnimParams(void *, int cells, int animations, int charName);
int AddDisplayChild(void *container, void *child);
void SetControlVisibility(void *, int);
}

#define DEMO_PLAYBACK_CALLBACK 86 /* AdvanceInstrumentDemoPlayback in gNoteEditorCallbacks */
#define PICKER_FIRST_ANIMATION 0x41

/* The bit fields of a widget that MusicWidget has as whole words. */
struct DrawFlagBits {
    u8 drawn : 1, rest : 7;
};
struct SpriteAttributeBits {
    u16 tile : 10, priority : 2, palette : 4;
};

#pragma always_inline on
static inline void SetDrawn(MusicWidget *widget, int drawn) {
    ((DrawFlagBits *)&widget->drawFlags)->drawn = drawn;
}
static inline short ToShort(int value) { return value; }

/* Sets up the instrument picker (MusicInstrumentPicker) with the scene's
 * sprite files: loads the two icon sheets, attaches the 40 widgets of the
 * melodic page and the 47 of the rhythm page to their layout tables and
 * numbers the group tabs, instrument, kit and drum buttons. The layouts'
 * animation numbers start at 0x41; `firstAnimation` is where the scene's
 * own file has them. */
extern "C" void SetUpInstrumentPicker(MusicInstrumentPicker *picker, int cells, int animations, int charName,
                                      u16 firstAnimation) {
    SetRomDirectory(gMusicEditorFolder);
    InitCanvasSurface(picker->images[PICKER_ICON_BUFFER], 2, 2);
    for (int i = 0; i < 14; i++)
        InitCanvasSurface((picker->images + PICKER_DRUM_PREVIEWS)[i], 2, 2);
    LoadCanvasCharFileWithFormat(picker->images[PICKER_INSTRUMENT_ICONS], str_GTSEOTone0_NCGR_P, 0, 1);
    LoadCanvasCharFileWithFormat(picker->images[PICKER_DRUM_ICONS], str_GTSEOTone1_NCGR_P, 0, 1);

    unsigned animationOffset = firstAnimation - PICKER_FIRST_ANIMATION;

    /* the melodic page */
    for (int i = 0; i < 40; i++) {
        SetSpriteAnimParams(&picker->widgets458[i], cells, animations, charName);
        picker->widgets458[i].animationOffset = ToShort(animationOffset);
        DISPLAY_VIRTUAL(&picker->widgets458[i])->ApplyLayout(&gMelodicPageLayout[i], picker);
        AddDisplayChild(&picker->list380, &picker->widgets458[i]);
    }
    for (int i = 1; i <= 6; i++) /* the group tabs, from the last */
        picker->widgets458[i].value = 6 - i;
    for (int i = 10; i <= 17; i++) /* the instruments of the group */
        picker->widgets458[i].value = i - 10;
    for (int i = 23; i <= 34; i++) /* the piano keys */
        picker->widgets458[i].value = gPickerKeyNotes[i - 23];
    picker->list380.owner = picker;
    picker->list380.callback5C = gNoteEditorCallbacks[DEMO_PLAYBACK_CALLBACK];
    SetDrawn(&picker->widgets458[7], 0);
    SetDrawn(&picker->widgets458[38], 0);

    /* the rhythm page */
    for (int i = 0; i < 47; i++) {
        SetSpriteAnimParams(&picker->widgets3EB0[i], cells, animations, charName);
        picker->widgets3EB0[i].animationOffset = ToShort(animationOffset);
        DISPLAY_VIRTUAL(&picker->widgets3EB0[i])->ApplyLayout(&gRhythmPageLayout[i], picker);
        AddDisplayChild(&picker->list3DD8, &picker->widgets3EB0[i]);
    }
    for (int i = 1; i <= 8; i++) /* the kits */
        picker->widgets3EB0[i].value = i - 1;
    for (int i = 14; i <= 27; i++) /* the drums */
        picker->widgets3EB0[i].value = i - 14;
    for (int i = 28; i <= 41; i++) /* the drum icons */
        ((SpriteAttributeBits *)&((DisplaySpriteControl *)&picker->widgets3EB0[i])->attributes)->priority = 3;
    SetDrawn(&picker->widgets3EB0[45], 0);

    AddDisplayChild(picker, &picker->list380);
    AddDisplayChild(picker, &picker->list3DD8);
    SetControlVisibility(picker, 0);
}
