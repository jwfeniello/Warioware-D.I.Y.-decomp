/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpJobEditorScreens ov015_021dee74_usa_Function
#define AddDisplayChild target_02010eb0
#define gBgLayers target_021a0ad0
#define ClearVramTile target_020085c0
#define AttachSpriteWidgetToVector target_020114b0
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define SetControlVisibility target_0200ea20
#define LoadPaletteFile target_02007a58
#define GetPaletteIndexForTarget target_02007eb0
#define gMessageBank target_021a2760
#define gNoCallback target_020bfc00
#define gPalettes target_021a0a6c
#define SetRomDirectory target_0200136c
#define PlayMusicOnce target_02005f30
#define LoadScreenSoundGroup target_0200604c
#define LoadCharacterGraphicsFile target_020088e0
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadObjCharFile target_0200aff0
#define LoadMessageBank target_0200c2e0
#define GetMessageString target_0200c3cc
#define DrawJobPartPreview target_021e1088
#define GetJobPartShape target_021e19c0
#define gSound target_020ca010
#define gSaveManager target_021a2d24
#define str_GTBB_NCLR target_021e3ad0
#define str_GTBO_NCLR target_021e3adc
#define str_GTBB_NCGR_P target_021e3ae8
#define str_GTBO_NCGR_P target_021e3af4
#define LoadCanvasCharFileWithFormat target_01ff8540
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define SetTilemapFormatAndSize target_02008ddc
#define ResetBackgroundLayers target_02009b20
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define JumpObjectMotionToStart target_0200e47c
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define MoveDisplayObjectSidewaysThen target_0200f388
#define MoveLeftThen target_0200f3b4
#define SetSpriteAnimParams target_020118bc
#define SelectRadioButton target_02011cc8
#define SetRadioChangeHandler target_02011dbc
#define AddRadioButtonArray target_02011ddc
#define StartDisplayFade target_02012198
#define SetTileLayer target_02016854
#define LoadWholeCreation target_0202be60
#define InitializeScenePromptControls target_02035678
#define DrawSpriteText_020375f0 target_020375f0
#define StartSceneHelpText target_02038de4
#define SetUpEventProcSprite target_02046ca8
#define ResumeTutorialScript target_02046d6c
#define ReleaseJobEditorResources target_021dfa90
#define DrawJobTitle target_021e0d18
#define RefreshJobPartIcons target_021e13f8
#define UpdateJobDeleteButton target_021e1954
#define gSubBg3 target_021a0b5c
#define SetUpJobEditorScreens_data_021e1c0c target_021e1c0c
#define SetUpJobEditorScreens_data_021e1c8c target_021e1c8c
#define SetUpJobEditorScreens_data_021e1d0c target_021e1d0c
#define SetUpJobEditorScreens_data_021e1d8c target_021e1d8c
#define SetUpJobEditorScreens_data_021e2dcc target_021e2dcc
#define SetUpJobEditorScreens_data_021e3138 target_021e3138
#define gJobEditorFolder target_021e3ac4
#define gJobEditorScreenFile target_021e3b00
#define str_GTBCanvas_NSCR target_021e3b0c
#define str_GTB_NCER target_021e3b1c
#define str_GTB_NANR target_021e3b28
#define str_Menu_Misc_ov015 target_021e3b34
#define str_MBaseBWindow0_NCGR_ov015 target_021e3b40
#define str_MBaseWindow0_NSCR_ov015 target_021e3b54
#define str_MBaseWindow1_NSCR_ov015 target_021e3b68
#define str_MBaseWindow2_NSCR_ov015 target_021e3b7c
#define gSubBg1 target_021a0b34
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
/* NAMES END */
#include "generated/member_callback.h"
#include "wwdiy/job_editor.h"
typedef MemberCallbackRecord CB;
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 LoadCanvasCharFileWithFormat(...);
s32 SetRomDirectory(...);
s32 ResetScreenSettings(...);
s32 ApplyDisplaySettings(...);
s32 PlayMusicOnce(...);
s32 LoadScreenSoundGroup(...);
s32 LoadPaletteFile(...);
s32 GetPaletteIndexForTarget(...);
s32 ClearVramTile(...);
s32 LoadCharacterGraphicsFile(...);
s32 SetTilemapFormatAndSize(...);
s32 FillTilemapRange(...);
s32 LoadScreenTilemap(...);
s32 ResetBackgroundLayers(...);
s32 SetSpriteAnimationIndex(...);
s32 LoadObjCharFile(...);
s32 LoadCellBankFile(...);
s32 LoadAnimationBankFile(...);
s32 LoadMessageBank(...);
s32 GetMessageString(...);
s32 JumpObjectMotionToStart(...);
s32 JumpObjectMotionToForwardEnd(...);
s32 SetControlVisibility(...);
s32 SetMotionReverse(...);
s32 MoveDisplayObjectSidewaysThen(SceneList *, s32, s32, u8 *, CB);
s32 MoveLeftThen(SceneSprite *, s32, s32, u8 *, CB);
s32 AddDisplayChild(...);
s32 AttachSpriteWidgetToVector(...);
s32 SetSpriteAnimParams(...);
s32 SelectRadioButton(...);
s32 SetRadioChangeHandler(...);
s32 AddRadioButtonArray(...);
s32 StartDisplayFade(...);
s32 SetTileLayer(...);
s32 LoadWholeCreation(...);
s32 InitializeScenePromptControls(...);
s32 DrawSpriteText_020375f0(...);
s32 StartSceneHelpText(...);
s32 SetUpEventProcSprite(...);
s32 ResumeTutorialScript(...);
s32 ReleaseJobEditorResources(...);
s32 DrawJobTitle(...);
s32 DrawJobPartPreview(...);
s32 RefreshJobPartIcons(...);
s32 UpdateJobDeleteButton(...);
s32 GetJobPartShape(...);

extern u32 gNoCallback[];
extern s32 gJobSelectedPart;
/* Probably the sound system: LoadScreenSoundGroup and
 * PlayMusicOnce take it. */
extern u8 gSound[];
/* gBgLayers[3] and [7], declared apart to keep their own relocations
 * (see wwdiy/scene.h). */
extern BgLayer target_021a0b0c, gSubBg3;
extern u8 gMessageBank[];
extern s32 gJobEditorTab;
extern u8 gSaveManager[];
/* gSaveManager.selection[0]: the job chosen before this screen. */
extern u32 target_021cb86c;
/* Widget layout tables (AttachSpriteWidgetToVector), 64 bytes a widget. */
extern u8 SetUpJobEditorScreens_data_021e1c0c[];       /* tabs */
extern u8 SetUpJobEditorScreens_data_021e1c8c[];       /* titleWidgets */
extern u8 SetUpJobEditorScreens_data_021e1d0c[];       /* labelWidgets */
extern u8 SetUpJobEditorScreens_data_021e1d8c[];       /* titleTabWidgets */
extern u8 SetUpJobEditorScreens_data_021e2dcc[];       /* widgets130F4 */
extern u8 target_021e3204[];       /* partButtons */
extern u8 target_021e3584[];       /* menuButtons */
extern u8 target_021e3684[];       /* partWidgets */
extern u8 gJobEditorCallbacks[];
/* The names of the two tab backgrounds (gJobEditorCallbacks entry 31). */
extern u32 SetUpJobEditorScreens_data_021e3138[];
/* File names. */
extern u8 gJobEditorFolder[];
extern u8 str_GTBB_NCLR[];
extern u8 str_GTBO_NCLR[];
extern u8 str_GTBB_NCGR_P[];
extern u8 str_GTBO_NCGR_P[];
extern u8 gJobEditorScreenFile[];
extern u8 str_GTBCanvas_NSCR[];
extern u8 str_GTB_NCER[];
extern u8 str_GTB_NANR[];
extern u8 str_Menu_Misc_ov015[];
extern u8 str_MBaseBWindow0_NCGR_ov015[];
extern u8 str_MBaseWindow0_NSCR_ov015[];
extern u8 str_MBaseWindow1_NSCR_ov015[];
extern u8 str_MBaseWindow2_NSCR_ov015[];
}

/* The scene seen as C++ classes, for the pointer-to-member conversions: the
 * scene's control at 0x38 is a second base class (SceneNode). BASE is the
 * scene converted to it; the conversion checks for null, as the retail
 * code does. */
struct SceneHead { u8 head[0x38]; };
struct SceneNode { u8 node[4]; };
struct SceneObject : SceneHead, SceneNode {};
#define BASE ((u8 *)static_cast<SceneNode *>((SceneObject *)(p)))
typedef void (SceneObject::*Action)();
typedef void (SceneNode::*Callback)();
/* Entry `index` of gJobEditorCallbacks converted to a callback of the
 * control. */
#define CALLBACK(index) static_cast<Callback>(((Action *)gJobEditorCallbacks)[index])

/* JobTabButton as the retail code addresses its attributes: through a
 * member at +0x100. Writing tabs[i].sprite.attributes compiles to
 * different address arithmetic. */
struct TabViewPart { u8 pad[0x64]; JobSpriteAttributes attributes; };
struct TabView { u8 pad[0x100]; TabViewPart part; u8 pad2[0x174 - 0x100 - 0x66]; };

/* Sets up the job editor's screens: loads the job as shipped into
 * originalGame and the message banks, sets both screens' layers, loads the
 * graphics, palettes and tilemaps, builds the widgets and attaches them to
 * the scene's control, sets up the script panel, the title editor and the
 * fade. Shows the parts tab, puts the cursor on the chosen part (or on the
 * first visible part if none is chosen yet), draws its preview and label,
 * then fades in. */
extern "C" void SetUpJobEditorScreens(JobEditor *editor) {
    u8 *p = (u8 *)editor;
    ScreenSettings *screens;
    s32 r;

    ReleaseJobEditorResources(editor);
    InitializeScenePromptControls(editor);
    /* The address goes through a byte pointer (+ 0); &target_021cb86c alone
     * allocates other registers. */
    { u32 *job = (u32 *)((u8 *)&target_021cb86c + 0); editor->job = *job;
    LoadWholeCreation(gSaveManager, editor->originalGame, 0 /* SAVE_KIND_GAME */, JOB_SAVE_GROUP, *job); }
    LoadMessageBank(gMessageBank, JOB_MESSAGE_BANK);
    LoadMessageBank(gMessageBank, JOB_HELP_BANK);
    screens = gScreens;
    ResetScreenSettings(screens);
    /* Sub screen words 0x08, 0x24, 0x30 and 0x68 are not named in scene.h. */
    *(u32 *)((u8 *)&screens[SCREEN_SUB] + 0x08) = 0;
    screens[SCREEN_SUB].unknown60 = 7;
    *(u32 *)((u8 *)&screens[SCREEN_SUB] + 0x24) = 1;
    *(u32 *)((u8 *)&screens[SCREEN_SUB] + 0x30) = 4;
    *(u32 *)((u8 *)&screens[SCREEN_SUB] + 0x68) = 1;
    screens[SCREEN_SUB].unknown64 = 2;
    screens[SCREEN_MAIN].layers = SCREEN_LAYER_OBJ | SCREEN_LAYER_BG2 | 3;  /* BG0-2 and OBJ */
    screens[SCREEN_SUB].layers = SCREEN_LAYER_OBJ | SCREEN_LAYER_BG3 | 3;   /* BG0, 1, 3 and OBJ */
    ApplyDisplaySettings(screens);
    SetRomDirectory(gJobEditorFolder);
    LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(0x14)], str_GTBB_NCLR, 0);
    LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(0x24)], str_GTBB_NCLR, 0);
    LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(0x18)], str_GTBO_NCLR, 0);
    LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(0x28)], str_GTBO_NCLR, 0);
    LoadCharacterGraphicsFile(0x14, str_GTBB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x24, str_GTBB_NCGR_P, 0, 1);
    LoadObjCharFile(0x10, str_GTBO_NCGR_P, 0, 1);
    LoadObjCharFile(0x20, str_GTBO_NCGR_P, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    SetTilemapFormatAndSize(&gSubBg1, 3, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[1].visible = 1;
    gBgLayers[2].visible = 1;
    gBgLayers[3].visible = 1;
    gBgLayers[4].visible = 1;
    gBgLayers[5].visible = 1;
    gBgLayers[6].visible = 1;
    gBgLayers[7].visible = 1;
    FillTilemapRange(&gMainBg1, 0);
    FillTilemapRange(&gMainBg2, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    FillTilemapRange(&gSubBg0, 0);
    FillTilemapRange(&gSubBg1, 0);
    FillTilemapRange(&gSubBg2, 0);
    FillTilemapRange(&gSubBg3, 0);
    LoadScreenTilemap(gBgLayers, gJobEditorScreenFile, 0, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[4].visible = 1;
    {
    u32 *names = SetUpJobEditorScreens_data_021e3138;
    u8 *base = editor->tabBackgrounds[0];
    for (s32 i = 0; i < JOB_TABS; i++) {
        LoadScreenTilemap(base + i * 0x14, names[i], 0, 0);
    }
    }
    LoadScreenTilemap(editor->partFrame, str_GTBCanvas_NSCR, 0, 0);
    editor->sprites.files[0] = (void *)LoadCellBankFile(&editor->sprites.cells, str_GTB_NCER, 0);
    editor->sprites.files[1] = (void *)LoadAnimationBankFile(&editor->sprites.animations, str_GTB_NANR, 0);
    SetRomDirectory(str_Menu_Misc_ov015);
    LoadCanvasCharFileWithFormat(&editor->messageBackground, str_MBaseBWindow0_NCGR_ov015, 0, 0);
    LoadScreenTilemap(editor->tilemap12534, str_MBaseWindow0_NSCR_ov015, 0, 0);
    LoadScreenTilemap(editor->promptFrame, str_MBaseWindow1_NSCR_ov015, 0, 0);
    LoadScreenTilemap(editor->deletePromptFrame, str_MBaseWindow2_NSCR_ov015, 0, 0);
    ClearVramTile(0x14, 0);
    ClearVramTile(0x15, 0);
    ClearVramTile(0x16, 0);
    ClearVramTile(0x17, 0);
    ClearVramTile(0x24, 0);
    ClearVramTile(0x25, 0);
    ClearVramTile(0x26, 0);
    ClearVramTile(0x27, 0);
    ClearVramTile(0x27, 1);

    AddRadioButtonArray(&editor->tabGroup, editor->tabs, SetUpJobEditorScreens_data_021e1c0c, JOB_TABS, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    AttachSpriteWidgetToVector(&editor->menuList, editor->menuButtons, target_021e3584, 4, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    AttachSpriteWidgetToVector(&editor->list1301C, editor->widgets130F4, SetUpJobEditorScreens_data_021e2dcc, 4, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    AttachSpriteWidgetToVector(&editor->titleList, editor->titleWidgets, SetUpJobEditorScreens_data_021e1c8c, 2, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    AttachSpriteWidgetToVector(&editor->labelPanel, editor->labelWidgets, SetUpJobEditorScreens_data_021e1d0c, 2, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    AttachSpriteWidgetToVector(&editor->partList, editor->partWidgets, target_021e3684, JOB_PART_WIDGETS, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    AttachSpriteWidgetToVector(&editor->titleTabList, editor->titleTabWidgets, SetUpJobEditorScreens_data_021e1d8c, 2, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    AttachSpriteWidgetToVector(&editor->partButtonList, editor->partButtons, target_021e3204, 2, BASE, editor->sprites.cells, editor->sprites.animations, 0);
    SetRadioChangeHandler(&editor->tabGroup, BASE, CALLBACK(JOB_CB_SWITCH_TAB));
    AddDisplayChild(&editor->base.control, &editor->tabGroup);
    AddDisplayChild(&editor->base.control, &editor->menuList);
    AddDisplayChild(&editor->base.control, &editor->list1301C);
    AddDisplayChild(&editor->base.control, &editor->labelPanel);
    AddDisplayChild(&editor->base.control, &editor->titleList);
    AddDisplayChild(&editor->base.control, &editor->partList);
    AddDisplayChild(&editor->base.control, &editor->titleTabList);
    AddDisplayChild(&editor->base.control, &editor->partButtonList);
    AddDisplayChild(&editor->base.control, &editor->savingSprite);
    AddDisplayChild(&editor->base.control, &editor->titleEditor);
    AddDisplayChild(&editor->base.control, editor->base.widgets);
    AddDisplayChild(&editor->base.control, &editor->base.promptList);
    AddDisplayChild(&editor->base.control, &editor->fade);
    AddDisplayChild(&editor->base.control, &editor->scriptPanel);
    SetUpEventProcSprite(&editor->scriptPanel, editor->sprites.cells, editor->sprites.animations, 0, 0x22);
    editor->scriptPanel.receiver = BASE;
    editor->scriptPanel.fade = &editor->fade;
    editor->scriptPanel.panel = editor->base.panel;
    editor->scriptPanel.promptList = &editor->base.promptList;
    editor->scriptPanel.promptFrame = editor->promptFrame;
    editor->scriptPanel.unknownD8 = 0x200;
    *(Callback *)&editor->scriptPanel.onLeave = CALLBACK(JOB_CB_LEAVE_2);
    *(Callback *)&editor->scriptPanel.onOpenScene = CALLBACK(JOB_CB_OPEN_WIDGET_SCENE);
    ResumeTutorialScript(&editor->scriptPanel);
    StartSceneHelpText(editor, GetMessageString(gMessageBank, JOB_MSG_HELP));
    /* SceneBase.helpText + 0x50 (0x2334): set after the sub screen text
     * changes; scene.h does not name it. */
    editor->base.helpText[0x50] = 1;
    editor->titleEditor.receiver = BASE;
    SetControlVisibility(&editor->titleEditor, 0);
    SelectRadioButton(&editor->tabGroup, (s16)gJobEditorTab);
    for (s32 i = 0; i < JOB_TABS; i++) {
        u8 notShown = (i != gJobEditorTab) ? 1 : 0;
        ((TabView *)editor->tabs)[i].part.attributes.priority = notShown;
    }
    SetSpriteAnimParams(&editor->savingSprite, editor->sprites.cells, editor->sprites.animations, 0);
    editor->savingSprite.sprite.x = 0x80;
    editor->savingSprite.sprite.y = 0x6c;
    editor->savingSprite.sprite.receiver = BASE;
    SetControlVisibility(&editor->savingSprite, 0);
    MoveDisplayObjectSidewaysThen(&editor->labelPanel, 0x48, 8, BASE, *(CB *)gNoCallback);
    JumpObjectMotionToForwardEnd(&editor->labelPanel);
    SetMotionReverse(&editor->labelPanel, 1);
    MoveLeftThen(&editor->widgets130F4[JOB_WIDGET_TAB_TITLE], 0x48, 8, BASE, *(CB *)gNoCallback);
    editor->fade.receiver = BASE;
    editor->fade.flag21 = 1;
    StartDisplayFade(&editor->fade, 1, 0x10, 1, 1);
    *(CB *)&editor->fade.done = *(CB *)gNoCallback;
    SetTileLayer(&editor->partCanvasView, &editor->partCanvas, 0x27, 2);
    editor->partCanvasView = &editor->partCanvas;
    DrawJobTitle(editor);
    SetControlVisibility(&editor->partList, 1);
    SetControlVisibility(&editor->titleTabList, 0);
    SetControlVisibility(&editor->partButtonList, 1);
    RefreshJobPartIcons(editor);
    if (gJobSelectedPart == JOB_NO_PART) {
        for (s32 i = 0; i < JOB_PARTS; i++) {
            if (((JobControlFlags *)&editor->partWidgets[JOB_PART_FRAME(i)].flags)->visible) {
                r = GetJobPartShape(editor, i);
                SetSpriteAnimationIndex(editor->partWidgets[JOB_CURSOR].image, (s16)(r + JOB_CURSOR_ANIMATION));
                {
                    s16 y = editor->partWidgets[JOB_PART_FRAME(i)].y;
                    s16 x = editor->partWidgets[JOB_PART_FRAME(i)].x;
                    editor->partWidgets[JOB_CURSOR].x = x;
                    editor->partWidgets[JOB_CURSOR].y = y;
                }
                gJobSelectedPart = i;
                DrawJobPartPreview(editor);
                break;
            }
        }
    } else {
        r = GetJobPartShape(editor, gJobSelectedPart);
        SetSpriteAnimationIndex(editor->partWidgets[JOB_CURSOR].image, (s16)(r + JOB_CURSOR_ANIMATION));
        {
            SceneSprite *frame = &editor->partWidgets[JOB_PART_FRAME(gJobSelectedPart)];
            s16 y = frame->y;
            s16 x = frame->x;
            editor->partWidgets[JOB_CURSOR].x = x;
            editor->partWidgets[JOB_CURSOR].y = y;
        }
        DrawJobPartPreview(editor);
    }
    /* The part's label: JOB_MSG_PART_LABELS + job * JOB_PARTS + part, in
     * this order of additions. */
    r = GetMessageString(gMessageBank, gJobSelectedPart + (editor->job * JOB_PARTS + 6 + 0x340000));
    DrawSpriteText_020375f0(&editor->labelWidgets[1], r);
    UpdateJobDeleteButton(editor);
    JumpObjectMotionToStart(&editor->labelPanel);
    LoadScreenSoundGroup(gSound, 0x10);
    PlayMusicOnce(gSound, 0x155);
}
