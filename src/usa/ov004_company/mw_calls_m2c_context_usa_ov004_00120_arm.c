/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollOffsetsFromControl ov004_021e9858_usa_context
#define SetBgScrollFromControlPos ov004_021e97e8_usa_context
#define OpenTechniqueGame ov004_021e9d7c_usa_context
#define SetBgScrollFromControlPosAlt ov004_021e9820_usa_context
#define ForwardSecondArg ov004_021e87f8_usa_context
#define gScreens target_020c94f4
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define RequestSceneMode target_02002298
#define SaveWidgetPositionAndReset target_0200ee98
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define LoadSaveRecordToBuffer target_0202be60
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/company.h"

/* Declared without parameters, as the matched code was built. */
void RequestSceneMode();
void SaveWidgetPositionAndReset();
void LoadSaveRecordToBuffer();
extern int gSaveManager;
extern int gSaveManagerHigh;             /* gSaveManager + 0x28000 */
extern s16 gCompanyEntry;
extern s32 GetAbsoluteX();
extern s32 GetAbsoluteY();
extern s32 gEditLock;
extern s32 target_021b5d24;               /* SaveManager.workBuffers[1] */
extern u8 gCompanyRoom;

/* SaveManager.writeRecord (0x28B2C), as an offset from gSaveManagerHigh. */
#define SAVE_WRITE_RECORD_HIGH 0xB2C
/* gEditLock for a lesson (EDIT_SESSION_LESSON in wwdiy/microgame_editor.h). */
#define EDIT_LOCK_LESSON 4
/* Scene mode RequestSceneMode opens for a technique, probably the
 * microgame editor (ov019). */
#define SCENE_MODE_TECHNIQUE 0xD

/* Widget step callbacks that make a BG layer follow a control: these set
 * the scroll of main BG0 and BG2 to minus the control's absolute
 * position. */
void SetScrollOffsetsFromControl(CompanyScene *scene, s32 control) {
    gScreens[SCREEN_MAIN].bgScroll[0][0] = (s32) (0 - GetAbsoluteX((void *) control));
    gScreens[SCREEN_MAIN].bgScroll[0][1] = (s32) (0 - GetAbsoluteY((void *) control));
    gScreens[SCREEN_MAIN].bgScroll[2][0] = (s32) (0 - GetAbsoluteX((void *) control));
    gScreens[SCREEN_MAIN].bgScroll[2][1] = (s32) (0 - GetAbsoluteY((void *) control));
}

/* The same for main BG3. */
void SetBgScrollFromControlPos(CompanyScene *scene, s32 control) {
    gScreens[SCREEN_MAIN].bgScroll[3][0] = (s32) (0 - GetAbsoluteX((void *) control));
    gScreens[SCREEN_MAIN].bgScroll[3][1] = (s32) (0 - GetAbsoluteY((void *) control));
}

/* Opens the chosen technique (gCompanyEntry): the room on return is the
 * result room; the technique's game is loaded into work buffer 1, which
 * becomes the record to write; the edit lock is set to "lesson"; then
 * scene mode 13 is requested. */
void OpenTechniqueGame(CompanyScene *scene) {
    gCompanyRoom = COMPANY_ROOM_RESULT;
    *(s32 **)((u8 *)&gSaveManagerHigh + SAVE_WRITE_RECORD_HIGH) = &target_021b5d24;
    LoadSaveRecordToBuffer((s32) &gSaveManager, &target_021b5d24, 0, 8U, (s32) gCompanyEntry);
    gEditLock = EDIT_LOCK_LESSON;
    RequestSceneMode(scene->base.manager, SCENE_MODE_TECHNIQUE);
}

/* The same as SetBgScrollFromControlPos for main BG2. */
void SetBgScrollFromControlPosAlt(CompanyScene *scene, s32 control) {
    gScreens[SCREEN_MAIN].bgScroll[2][0] = (s32) (0 - GetAbsoluteX((void *) control));
    gScreens[SCREEN_MAIN].bgScroll[2][1] = (s32) (0 - GetAbsoluteY((void *) control));
}

/* A callback that resets `control`'s position (SaveWidgetPositionAndReset). */
void ForwardSecondArg(s32 scene, s32 control) {
    SaveWidgetPositionAndReset((void *) control);
}
