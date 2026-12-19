/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionAssemblyCursor ov012_021e9280_usa_m2c_sweep_sp2p4_natural
#define UpdateMakerHelpText ov012_021e9b10_usa_m2c_sweep_sp2p4_byte
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define PlaceDisplayObjectAt target_0200ef78
#define MoveDisplayObjectToObject target_0200f144
#define SetEntryAnimation target_02011960
#define RestartHelpText target_02017330
/* NAMES END */
typedef int s32;
typedef short s16;
#include "wwdiy/microgame_maker.h"

s32 SetControlVisibility();
s32 PlaceDisplayObjectAt();
s32 MoveDisplayObjectToObject();
s32 SetEntryAnimation();
s32 RestartHelpText();
extern s32 gMessageBank;
extern s32 gMakerInfoItem;
extern s32 gMakerAssemblyItem;
extern s32 gMakerArtItem;
s32 GetMessageString();

/* Puts the assembly tab's cursor on the assembly item, at once or over 8
 * frames, gives it the item's animation and shows the command sprite on
 * the command item. */
void PositionAssemblyCursor(MicrogameMaker *scene, s32 immediate) {
    s32 onCommand;

    if (immediate != 0) {
        PlaceDisplayObjectAt(&scene->assemblyItems[ASSEMBLY_CURSOR], &scene->assemblyItems[gMakerAssemblyItem]);
    } else {
        MoveDisplayObjectToObject(&scene->assemblyItems[ASSEMBLY_CURSOR], &scene->assemblyItems[gMakerAssemblyItem], 8, 4);
    }
    SetEntryAnimation(&scene->assemblyItems[ASSEMBLY_CURSOR], gMakerAssemblyItem, 0);
    onCommand = gMakerAssemblyItem == ASSEMBLY_COMMAND;
    SetControlVisibility(&scene->commandSprite, onCommand);
}

/* Sets the help bar's text for the tab and item shown (0xB0005 background,
 * 0xB0006 object, 0xB0009 music, 0xB0000 + assembly item, 0xB0007 + info
 * item) and restarts its scrolling. */
void UpdateMakerHelpText(MicrogameMaker *scene) {
    s16 tab;
    s32 isObject;

    tab = scene->tabGroup.selected;
    switch (tab) {
    default:
        break;
    case MAKER_TAB_ART:
        isObject = gMakerArtItem != MAKER_ART_BACKGROUND;
        MAKER_HELP_BAR(scene)->text = (const char *)GetMessageString(&gMessageBank, isObject + MAKER_MSG_HELP_TEXT + 5);
        break;
    case MAKER_TAB_MUSIC:
        MAKER_HELP_BAR(scene)->text = (const char *)GetMessageString(&gMessageBank, MAKER_MSG_HELP_TEXT + 9);
        break;
    case MAKER_TAB_ASSEMBLY:
        MAKER_HELP_BAR(scene)->text = (const char *)GetMessageString(&gMessageBank, gMakerAssemblyItem + MAKER_MSG_HELP_TEXT);
        break;
    case MAKER_TAB_INFO:
        MAKER_HELP_BAR(scene)->text = (const char *)GetMessageString(&gMessageBank, gMakerInfoItem + MAKER_MSG_HELP_TEXT + 7);
        break;
    }
    RestartHelpText(MAKER_HELP_BAR(scene));
    MAKER_HELP_BAR(scene)->changed = 1;
}
