/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SnapListScroll ov004_021e6478_usa_m2c_consensus_sweep_sp2p4_byte
#define SelectClassDoor ov004_021e6b4c_usa_m2c_consensus_sweep_sp2p4_natural
#define SelectJobsDoor ov004_021e6be0_usa_m2c_consensus_sweep_sp2p4_natural
#define SelectDojoDoor ov004_021e6c74_usa_m2c_consensus_sweep_sp2p4_natural
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMessageWindowText target_02043ae4
#define DrawLobbyDoors target_021e42a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/company.h"

extern s32 gMessageBank;
extern u8 gCompanyDoor;
s8 * GetMessageString(void *, s32);
void PlaySoundEffect(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetMessageWindowText(void *, s32);
void DrawLobbyDoors(void *, u8);

/* A halfword at +0x12 of widgets[0], probably its current y (the snap
 * below compares it with the three rest positions). */
#define WIDGET_Y12(widget) (*(s16 *)((u8 *)(widget) + 0x12))
/* The three rest positions of widgets[0] and the scrollState each gives. */
#define SNAP_TOP_Y (-0x24)         /* scrollState 1 */
#define SNAP_MIDDLE_Y (-4)         /* scrollState 0 */
#define SNAP_BOTTOM_Y 0x1C         /* scrollState 2 */
#define SNAP_FRAMES 4
/* Sound played on base.sounds[0] when a door is chosen. */
#define SOUND_DOOR 0xE

/* Moves widgets[0] to the nearest of its three rest positions (y 28 from
 * 12 up to 28, y -4 from -20 to 12, y -36 from -36 to -20; nothing outside)
 * over four frames, and records which in scrollState. */
void SnapListScroll(CompanyScene *scene) {
    s16 y;

    y = WIDGET_Y12(&scene->widgets[0]);
    if (((s32) y >= 0xC) && ((s32) y < 0x1C)) {
        scene->scrollState = 2;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, SNAP_BOTTOM_Y, SNAP_FRAMES, SNAP_FRAMES);
        return;
    }
    if (((s32) y > -4) && ((s32) y < 0xC)) {
        scene->scrollState = 0;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, SNAP_MIDDLE_Y, SNAP_FRAMES, SNAP_FRAMES);
        return;
    }
    if (((s32) y > -0x14) && ((s32) y < -4)) {
        scene->scrollState = 0;
        MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, SNAP_MIDDLE_Y, SNAP_FRAMES, SNAP_FRAMES);
        return;
    }
    if ((s32) y <= -0x24) {
        return;
    }
    if ((s32) y > -0x14) {
        return;
    }
    scene->scrollState = 1;
    MoveWidgetToAbsolutePositionAlt(&scene->widgets[0], 0, SNAP_TOP_Y, SNAP_FRAMES, SNAP_FRAMES);
}

/* The three door handlers of the lobby: unless the door is already
 * selected, select it, redraw the doors, move the cursor to `door` (the
 * pressed sprite), play the door sound and show the door's message. */
void SelectClassDoor(CompanyScene *scene, s32 door) {
    if (gCompanyDoor == COMPANY_DOOR_CLASS) {
        return;
    }
    gCompanyDoor = COMPANY_DOOR_CLASS;
    DrawLobbyDoors(scene, 0U);
    ActivateButtonAndPlaySound(scene, &scene->lobbySprites[COMPANY_LOBBY_CURSOR], 0U, 0, 0);
    MoveSpriteToObjectPos(&scene->lobbySprites[COMPANY_LOBBY_CURSOR], (void *) door, 8U, 4);
    PlaySoundEffect(scene->base.sounds[0], SOUND_DOOR);
    SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(0x16C)));
}

void SelectJobsDoor(CompanyScene *scene, s32 door) {
    if (gCompanyDoor == COMPANY_DOOR_JOBS) {
        return;
    }
    gCompanyDoor = COMPANY_DOOR_JOBS;
    DrawLobbyDoors(scene, 1U);
    ActivateButtonAndPlaySound(scene, &scene->lobbySprites[COMPANY_LOBBY_CURSOR], 0U, 0, 0);
    MoveSpriteToObjectPos(&scene->lobbySprites[COMPANY_LOBBY_CURSOR], (void *) door, 8U, 4);
    PlaySoundEffect(scene->base.sounds[0], SOUND_DOOR);
    SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(0x167)));
}

void SelectDojoDoor(CompanyScene *scene, s32 door) {
    if (gCompanyDoor == COMPANY_DOOR_DOJO) {
        return;
    }
    gCompanyDoor = COMPANY_DOOR_DOJO;
    DrawLobbyDoors(scene, 2U);
    ActivateButtonAndPlaySound(scene, &scene->lobbySprites[COMPANY_LOBBY_CURSOR], 0U, 1, 0);
    MoveSpriteToObjectPos(&scene->lobbySprites[COMPANY_LOBBY_CURSOR], (void *) door, 8U, 4);
    PlaySoundEffect(scene->base.sounds[0], SOUND_DOOR);
    SetMessageWindowText(scene->base.messageWindow, (s32) GetMessageString(&gMessageBank, COMPANY_MESSAGE(0x168)));
}
