/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPlayScene ov020_021df314_usa_Function
#define PushShownMotionKeyframe target_0200d75c
#define AddDisplayChild target_02010eb0
#define gPlayMode target_021a2c38
#define gPlaySet target_021a2c78
#define LoadPaletteFile target_02007a58
#define gPlayRoundRule target_021a2c80
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimParams target_020118bc
#define LoadPaletteFileToBuffer target_02007a6c
#define SetSpriteAnimationIndex target_0200aa2c
#define DropSetCartridge target_021e4624
#define SetRomDirectory target_0200136c
#define CopyPalette target_02007a24
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define LoadCreationHeader target_0202bddc
#define gSaveManager target_021a2d24
#define AddTilemapPalette target_02009718
#define LoadObjCharFile target_0200aff0
#define NextMicrogameRandomValue target_01ff8024
#define LoadFile target_02001304
#define StartDisplayFade target_02012198
#define NNS_G2dFontInitAuto target_02089fc4
#define ShutdownSceneThread target_021e08a8
#define StartPlayOpening target_021e3108
#define gSound target_020ca010
#define LoadCanvasCharFile target_01ff863c
#define CopyPaletteRange target_02007a40
#define LoadPaletteFileForTarget target_02007f08
#define ResetBackgroundLayers target_02009b20
#define ResetAllBackgroundLayers target_02009bc8
#define ResetMicrogameRuntime target_01ff9ccc
#define SetRuntimeTempo target_021e089c
#define GetPaletteIndexForTarget target_02007eb0
#define SetControlVisibility target_0200ea20
#define AllocSoundHeaps target_02005dc0
#define LoadSoundGroupIntoHeap target_02005fb0
#define ResetPlayRoundList target_021e4e04
#define gSaveManagerHigh target_021cad24
#define str_GPBaseOTVF_NCGR_P target_021e7de8
#define str_GPBaseFB0_NCGR_P target_021e7dfc
#define str_GPBaseFT0_NCGR_P target_021e7e10
#define str_GPBaseBTVF0_NCGR_P target_021e7e24
#define str_GPBaseBWTVF2_NCGR_P target_021e7e38
#define str_GPBaseBWTVF1_NCGR_P target_021e7e4c
#define str_GPBaseBWTVF0_NCGR_P target_021e7e60
#define str_GPBaseOB_NCGR_P target_021e7e74
#define str_GPBaseB_NCLR target_021e7e84
#define str_GPBaseO_NCLR target_021e7e94
#define str_GPBaseFB_NCLR target_021e7ea4
#define str_GPBaseFT_NCLR target_021e7eb4
#define str_GPBaseFont_NCLR target_021e7ec4
#define str_GPBaseBTVF_NCLR target_021e7ed4
#define str_GPBaseBWTVF2_NCLR target_021e7ee4
#define str_GPBaseBWTVF1_NCLR target_021e7ef8
#define str_GPBaseBWTVF0_NCLR target_021e7f0c
#define str_GPBaseFB0_NSCR target_021e7f20
#define str_GPBaseFT0_NSCR target_021e7f30
#define str_GPBaseTVF0_NSCR target_021e7f40
#define str_GPBaseWTVF2_NSCR target_021e7f50
#define str_GPBaseWTVF1_NSCR target_021e7f64
#define str_GPBaseWTVF0_NSCR target_021e7f78
#define str_GPBaseB_NCER target_021e7f8c
#define str_GPBaseB_NANR target_021e7f9c
#define str_GPBaseT_NCER target_021e7fac
#define str_GPBaseT_NANR target_021e7fbc
#define str_GPBaseTVF_NCER target_021e7fcc
#define str_GPBaseTVF_NANR target_021e7fdc
#define str_GPBaseOTVF_NCLR target_021e7fec
#define str_Menu_Shop_ov020 target_021e7ffc
#define str_ShopO_Shelf_NCGR_P_ov020 target_021e8008
#define str_ShopO_Shelf_NCER_ov020 target_021e801c
#define str_ShopO_Shelf_NANR_ov020 target_021e8030
#define str_Common_ov020 target_021e8044
#define str_OrderFont24_NFTR_ov020 target_021e804c
#define str_OrderFont16_NFTR_ov020 target_021e8060
#define gPalettes target_021a0a6c
#define gRandom target_01ffe200
#define gBgLayers target_021a0ad0
#define gPlaySteps target_021e77e0
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
typedef unsigned int u32;
typedef int s32;
typedef short s16;

/* The void functions are declared to return int: the code is scheduled
 * differently otherwise. */
extern "C" {
int SetRomDirectory(const char *folder);            /* the folder the next files are in */
int LoadObjCharFile(int target, const char *file, int offset, int compressed);
int LoadCanvasCharFileWithFormat(void *, const char *file, int, int);
int LoadCanvasCharFile(void *, const char *file, int, int);
int LoadPaletteFile(u8 *palette, const char *file, int);
int LoadPaletteFileToBuffer(u8 *palette, const char *file, int, int first, int bytes);
int CopyPaletteRange(u8 *palette, int offset, u8 *source, int sourceOffset, int bytes);
int CopyPalette(void *palette, int offset, u8 *source);
int LoadPaletteFileForTarget(void *palettes, int target, const char *file, int);
int LoadScreenTilemap(u8 *tilemap, const char *file, int, int);
int AddTilemapPalette(u8 *tilemap, int palette);
int ResetBackgroundLayers(BgLayer *);
int ResetAllBackgroundLayers(BgLayer *);
int ResetMicrogameRuntime(void *, int seed);
void SetRuntimeTempo(void *, int tempo);
int NextMicrogameRandomValue(...);
void *LoadFile(...);
void *LoadCellBankFile(...);
void *LoadAnimationBankFile(...);
int GetPaletteIndexForTarget(...);
int AddDisplayChild(void *list, void *child);
int SetControlVisibility(void *control, int visible);
int SetSpriteAnimParams(void *sprite, int palette, int characters, int firstTile);
int SetSpriteAnimationIndex(u8 *image, int animation);
int PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int last);
int StartDisplayFade(void *, int mode, int frames, int, int);
int NNS_G2dFontInitAuto(u8 *font, void *file);
int AllocSoundHeaps(u8 *sound);
int LoadSoundGroupIntoHeap(u8 *sound, int, int);
int LoadCreationHeader(SaveManager *, u32 *header, int kind, int source, int slot);
int DropSetCartridge(MicrogamePlay *, void *leaving, void *entering, u32 *header, int hold, int end);
int ResetPlayRoundList(void *);
void ShutdownSceneThread(MicrogamePlay *);
void StartPlayOpening(MicrogamePlay *);
extern u8 gSound[];
extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
extern int target_021e763c;            /* u8[]: per save index of PLAY_MODE_SLOT_8, whether the
                                        * display keeps its frame; read as an int array here */
extern const char target_021e7ddc, str_GPBaseOTVF_NCGR_P, str_GPBaseFB0_NCGR_P, str_GPBaseFT0_NCGR_P, str_GPBaseBTVF0_NCGR_P,
    str_GPBaseBWTVF2_NCGR_P, str_GPBaseBWTVF1_NCGR_P, str_GPBaseBWTVF0_NCGR_P, str_GPBaseOB_NCGR_P, str_GPBaseB_NCLR, str_GPBaseO_NCLR,
    str_GPBaseFB_NCLR, str_GPBaseFT_NCLR, str_GPBaseFont_NCLR, str_GPBaseBTVF_NCLR, str_GPBaseBWTVF2_NCLR, str_GPBaseBWTVF1_NCLR,
    str_GPBaseBWTVF0_NCLR, str_GPBaseFB0_NSCR, str_GPBaseFT0_NSCR, str_GPBaseTVF0_NSCR, str_GPBaseWTVF2_NSCR, str_GPBaseWTVF1_NSCR,
    str_GPBaseWTVF0_NSCR, str_GPBaseB_NCER, str_GPBaseB_NANR, str_GPBaseT_NCER, str_GPBaseT_NANR, str_GPBaseTVF_NCER,
    str_GPBaseTVF_NANR, str_GPBaseOTVF_NCLR, str_Menu_Shop_ov020, str_ShopO_Shelf_NCGR_P_ov020, str_ShopO_Shelf_NCER_ov020, str_ShopO_Shelf_NANR_ov020,
    str_Common_ov020, str_OrderFont24_NFTR_ov020, str_OrderFont16_NFTR_ov020;
}
/* The files (str_Menu_GPB-021e8060). */
#define DIR_PLAY (&target_021e7ddc)               /* "Menu/GPB" */
#define FILE_SPRITE_TILES (&str_GPBaseOTVF_NCGR_P)      /* "GPBaseOTVF.NCGR.P" */
#define FILE_FRAME_MAIN_TILES (&str_GPBaseFB0_NCGR_P)  /* "GPBaseFB0.NCGR.P" */
#define FILE_FRAME_SUB_TILES (&str_GPBaseFT0_NCGR_P)   /* "GPBaseFT0.NCGR.P" */
#define FILE_STAGE_TILES (&str_GPBaseBTVF0_NCGR_P)       /* "GPBaseBTVF0.NCGR.P": stages 0-4 */
#define FILE_SET_TILES (&str_GPBaseBWTVF2_NCGR_P)         /* "GPBaseBWTVF2.NCGR.P": the other sets */
#define FILE_THREE_TILES (&str_GPBaseBWTVF1_NCGR_P)       /* "GPBaseBWTVF1.NCGR.P": PLAY_MODE_THREE */
#define FILE_OTHER_TILES (&str_GPBaseBWTVF0_NCGR_P)       /* "GPBaseBWTVF0.NCGR.P": the other modes */
#define FILE_OBJECT_TILES (&str_GPBaseOB_NCGR_P)      /* "GPBaseOB.NCGR.P" */
#define FILE_BG_COLORS (&str_GPBaseB_NCLR)         /* "GPBaseB.NCLR" */
#define FILE_OBJ_COLORS (&str_GPBaseO_NCLR)        /* "GPBaseO.NCLR" */
#define FILE_FRAME_MAIN_COLORS (&str_GPBaseFB_NCLR) /* "GPBaseFB.NCLR" */
#define FILE_FRAME_SUB_COLORS (&str_GPBaseFT_NCLR)  /* "GPBaseFT.NCLR" */
#define FILE_FONT_COLORS (&str_GPBaseFont_NCLR)       /* "GPBaseFont.NCLR" */
#define FILE_STAGE_COLORS (&str_GPBaseBTVF_NCLR)      /* "GPBaseBTVF.NCLR" */
#define FILE_SET_COLORS (&str_GPBaseBWTVF2_NCLR)        /* "GPBaseBWTVF2.NCLR" */
#define FILE_THREE_COLORS (&str_GPBaseBWTVF1_NCLR)      /* "GPBaseBWTVF1.NCLR" */
#define FILE_OTHER_COLORS (&str_GPBaseBWTVF0_NCLR)      /* "GPBaseBWTVF0.NCLR" */
#define FILE_FRAME_MAIN_MAP (&str_GPBaseFB0_NSCR)    /* "GPBaseFB0.NSCR" */
#define FILE_FRAME_SUB_MAP (&str_GPBaseFT0_NSCR)     /* "GPBaseFT0.NSCR" */
#define FILE_STAGE_MAP (&str_GPBaseTVF0_NSCR)         /* "GPBaseTVF0.NSCR" */
#define FILE_SET_MAP (&str_GPBaseWTVF2_NSCR)           /* "GPBaseWTVF2.NSCR" */
#define FILE_THREE_MAP (&str_GPBaseWTVF1_NSCR)         /* "GPBaseWTVF1.NSCR" */
#define FILE_OTHER_MAP (&str_GPBaseWTVF0_NSCR)         /* "GPBaseWTVF0.NSCR" */
#define FILE_SCENE_CELLS (&str_GPBaseB_NCER)       /* "GPBaseB.NCER" */
#define FILE_SCENE_ANIMATIONS (&str_GPBaseB_NANR)  /* "GPBaseB.NANR" */
#define FILE_TEXT_CELLS (&str_GPBaseT_NCER)        /* "GPBaseT.NCER" */
#define FILE_TEXT_ANIMATIONS (&str_GPBaseT_NANR)   /* "GPBaseT.NANR" */
#define FILE_SETS_CELLS (&str_GPBaseTVF_NCER)        /* "GPBaseTVF.NCER" */
#define FILE_SETS_ANIMATIONS (&str_GPBaseTVF_NANR)   /* "GPBaseTVF.NANR" */
#define FILE_SPRITE_COLORS (&str_GPBaseOTVF_NCLR)     /* "GPBaseOTVF.NCLR" */
#define DIR_SHOP (&str_Menu_Shop_ov020)               /* "Menu/Shop" */
#define FILE_SHELF_TILES (&str_ShopO_Shelf_NCGR_P_ov020)       /* "ShopO_Shelf.NCGR.P": the cartridges */
#define FILE_SHELF_CELLS (&str_ShopO_Shelf_NCER_ov020)       /* "ShopO_Shelf.NCER" */
#define FILE_SHELF_ANIMATIONS (&str_ShopO_Shelf_NANR_ov020)  /* "ShopO_Shelf.NANR" */
#define DIR_COMMON (&str_Common_ov020)             /* "Common" */
#define FILE_FONT_24 (&str_OrderFont24_NFTR_ov020)           /* "OrderFont24.NFTR" */
#define FILE_FONT_16 (&str_OrderFont16_NFTR_ov020)           /* "OrderFont16.NFTR" */

/* The runtime's display object (MicrogamePlay.display): its virtual set-up
 * and the fields this function writes, at offsets from its start:
 * 0x10, 0x14   9, unknown
 * 0x10E0       the widget list its objects go to, &list2C2C
 * 0x1180       two shorts by the stage (190 + 2 * stage and the next); -1 for
 *              some games of PLAY_MODE_SLOT_8; probably the sounds of a won
 *              and a lost game */
struct PlayDisplay {
    virtual void slot0();
    virtual void slot1();
    virtual void setUp();
};
#define DISPLAY_FIELD(type, offset) (*(type *)((u8 *)play + (0x3F824 + (offset))))

/* The address of a member, computed from a byte pointer: &play->member
 * compiles differently in this long function. */
#define AT(member) ((u8 *)play + OFFSET_OF(MicrogamePlay, member))
#define NULL 0
#define PALETTE_OF(target) ((PaletteBuffer *)((0xC * GetPaletteIndexForTarget(target)) + (s32) gPalettes))
/* MenuSprite.target (wwdiy/menu_ui.h, the same class) of openingPictures[index]. */
#define PICTURE_TARGET(index) \
    (*(s16 *)((u8 *)play + (OFFSET_OF(MicrogamePlay, openingPictures[index]) + OFFSET_OF(MenuSprite, target))))
/* The offset of a MenuSprite field of cartridges[0]. */
#define CARTRIDGE_FIELD(field) (OFFSET_OF(MicrogamePlay, cartridges) + OFFSET_OF(MenuSprite, field))
/* When the cartridge after number n is let go: 2 to 5 ticks later, and one
 * more for every 8 cartridges (the division by 8 written out: n / 8 compiles
 * differently). */
#define NEXT_RELEASE(n) \
    (u16) (release + ((NextMicrogameRandomValue(&gRandom) & 3) + 2 + ((s32) ((n) + ((u32) ((n) >> 2) >> 0x1D)) >> 3)))
#define ROUND_BUTTON_COUNT (*(s32 *)AT(roundButtonCount))
#define STEP_WORD(step, word) (*(s32 *)((u8 *)gPlaySteps + ((step) * 8 + (word) * 4)))
#define LIST_MOTION(list) (AT(list) + OFFSET_OF(MenuList, motion))

/* The cartridges of the games of the set: cartridges[0-23] on one screen
 * and the copies [24-47] on the other. */
#define CARTRIDGES 24
#define CARTRIDGE_FALL 24          /* ticks from its release to `landed` */

/* The init of the play scene (vtable slot of Thunk_StartPlayScene_021e4da0):
 * frees what an earlier run left (ShutdownSceneThread), loads the graphics
 * of the frame, the stage picture of the mode (gPlayMode, gPlayRoundRule) and
 * the widgets, sets up the runtime and its display, attaches the widget
 * lists, and then, in the set modes, prepares the opening: the stage
 * pictures' keyframes and up to 24 cartridges of the set's games, built-in
 * or from the player's shelves, which fall one after another
 * (DropSetCartridge). Last come the fade in, the fonts, the stage's own
 * setUp and StartPlayOpening.
 * Draft: not matching yet; some gotos and casts keep the shape of the draft
 * that was measured. */
extern "C" void InitPlayScene(MicrogamePlay *play) {
    u32 header[0x40];              /* a CreationHeader */
    u8 *surfaceBase;
    u8 *controlBase;
    s16 side;
    s16 picture;                   /* the animation of the stage's picture */
    s32 adjust;
    s32 setGroup;
    s32 halfOffset;
    s32 entry;
    s32 count;
    s32 offset;
    s32 half;
    s32 slot;
    s32 release;                   /* when the next cartridge is let go, in ticks */
    s32 landed;                    /* when it is gone */
    signed char cartridge;
    u32 ownSet;
    MenuSprite *button;
    u8 *copy;
    u8 *halfBase;
    u8 *widget;
    u8 *buttons;
    void *receiver;
    void *fadeReceiver;
    void *listReceiver;
    void *stepReceiver;

    ShutdownSceneThread(play);
    SetRomDirectory(DIR_PLAY);
    LoadObjCharFile(0x30, FILE_SPRITE_TILES, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    ResetAllBackgroundLayers(gBgLayers);
    LoadCanvasCharFileWithFormat(AT(surfaces[0]), FILE_FRAME_MAIN_TILES, 0, 1);
    LoadCanvasCharFileWithFormat(AT(surfaces[1]), FILE_FRAME_SUB_TILES, 0, 1);
    switch (gPlayMode) {
    case PLAY_MODE_7:
    case PLAY_MODE_SLOT_8:
    case PLAY_MODE_SLOT_9:
    case PLAY_MODE_11:
        break;
    default:
        LoadCanvasCharFileWithFormat(AT(surfaces[2]), FILE_OTHER_TILES, 0, 1);
        break;
    case PLAY_MODE_SETS:
    case PLAY_MODE_SETS_TO_BOSS:
        switch (gPlayRoundRule) {
        default:
            LoadCanvasCharFileWithFormat(AT(surfaces[2]), FILE_SET_TILES, 0, 1);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            LoadCanvasCharFileWithFormat(AT(surfaces[2]), FILE_STAGE_TILES, 0, 1);
            break;
        }
        break;
    case PLAY_MODE_THREE:
        LoadCanvasCharFileWithFormat(AT(surfaces[2]), FILE_THREE_TILES, 0, 1);
        break;
    }
    LoadCanvasCharFile(AT(surfaces[3]), FILE_OBJECT_TILES, 0, 1);
    LoadPaletteFile(AT(resources[0]), FILE_BG_COLORS, 0);
    LoadPaletteFile(AT(resources[1]), FILE_OBJ_COLORS, 0);
    LoadPaletteFile(AT(resources[2]), FILE_FRAME_MAIN_COLORS, 0);
    LoadPaletteFile(AT(resources[3]), FILE_FRAME_SUB_COLORS, 0);
    LoadPaletteFile(AT(resources[4]), FILE_FONT_COLORS, 0);
    if (gPlayMode != PLAY_MODE_7) {
        LoadPaletteFile(AT(resources[5]), FILE_STAGE_COLORS, 0);
    }
    /* The stage picture's colours: by stage, or by the kind of mix. */
    switch (gPlayMode) {
    case PLAY_MODE_SETS:
    case PLAY_MODE_SETS_TO_BOSS:
        switch (gPlayRoundRule) {
        default:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            LoadPaletteFileToBuffer(AT(resources[0]), FILE_SET_COLORS, 0, 0, 0x40);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            CopyPaletteRange(AT(resources[0]), 0x94, AT(resources[5]), (((u32) gPlayRoundRule * 0x10) + 1) * 2, 0xA);
            break;
        case 5:                    /* shuffle */
        case 14:
        case 18:
            LoadPaletteFileToBuffer(AT(resources[0]), FILE_SET_COLORS, 0, 0, 0x40);
            break;
        case 6:                    /* ultra hard */
        case 15:
        case 19:
            LoadPaletteFileToBuffer(AT(resources[0]), FILE_SET_COLORS, 0, 0x40, 0x40);
            break;
        case 7:
        case 16:
        case 20:                   /* mirror */
            LoadPaletteFileToBuffer(AT(resources[0]), FILE_SET_COLORS, 0, 0x80, 0x40);
            break;
        case 8:
        case 17:
        case 21:
            LoadPaletteFileToBuffer(AT(resources[0]), FILE_SET_COLORS, 0, 0x80, 0x40);
            break;
        }
        break;
    case PLAY_MODE_THREE:
        LoadPaletteFile(AT(resources[0]), FILE_THREE_COLORS, 0);
        break;
    default:
        LoadPaletteFile(AT(resources[0]), FILE_OTHER_COLORS, 0);
        break;
    }
    LoadScreenTilemap(AT(bgResources[0]), FILE_FRAME_MAIN_MAP, 0, 0);
    LoadScreenTilemap(AT(bgResources[1]), FILE_FRAME_SUB_MAP, 0, 0);
    AddTilemapPalette(AT(bgResources[0]), 0xC);
    AddTilemapPalette(AT(bgResources[1]), 0xC);
    switch (gPlayMode) {
    case PLAY_MODE_7:
    case PLAY_MODE_SLOT_8:
    case PLAY_MODE_SLOT_9:
    case PLAY_MODE_11:
        break;
    default:
        LoadScreenTilemap(AT(bgResources[2]), FILE_OTHER_MAP, 0, 0);
        break;
    case PLAY_MODE_SETS:
    case PLAY_MODE_SETS_TO_BOSS:
        switch (gPlayRoundRule) {
        default:
            LoadScreenTilemap(AT(bgResources[2]), FILE_SET_MAP, 0, 0);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            LoadScreenTilemap(AT(bgResources[2]), FILE_STAGE_MAP, 0, 0);
            break;
        }
        break;
    case PLAY_MODE_THREE:
        LoadScreenTilemap(AT(bgResources[2]), FILE_THREE_MAP, 0, 0);
        break;
    }
    AddTilemapPalette(AT(bgResources[2]), 9);
    play->sprites[PLAY_SPRITES_SCENE].files[0] = LoadCellBankFile(AT(sprites[PLAY_SPRITES_SCENE].cells), FILE_SCENE_CELLS, 0);
    play->sprites[PLAY_SPRITES_SCENE].files[1] = LoadAnimationBankFile(AT(sprites[PLAY_SPRITES_SCENE].animations), FILE_SCENE_ANIMATIONS, 0);
    play->sprites[PLAY_SPRITES_TEXT].files[0] = LoadCellBankFile(AT(sprites[PLAY_SPRITES_TEXT].cells), FILE_TEXT_CELLS, 0);
    play->sprites[PLAY_SPRITES_TEXT].files[1] = LoadAnimationBankFile(AT(sprites[PLAY_SPRITES_TEXT].animations), FILE_TEXT_ANIMATIONS, 0);
    play->sprites[PLAY_SPRITES_SETS].files[0] = LoadCellBankFile(AT(sprites[PLAY_SPRITES_SETS].cells), FILE_SETS_CELLS, 0);
    play->sprites[PLAY_SPRITES_SETS].files[1] = LoadAnimationBankFile(AT(sprites[PLAY_SPRITES_SETS].animations), FILE_SETS_ANIMATIONS, 0);
    CopyPalette(PALETTE_OF(0x14), 0x120, AT(resources[0]));
    CopyPalette(PALETTE_OF(0x24), 0x120, AT(resources[0]));
    CopyPalette(PALETTE_OF(0x18), 0x120, AT(resources[1]));
    CopyPalette(PALETTE_OF(0x28), 0x120, AT(resources[1]));
    ((PlayDisplay *)AT(display))->setUp();
    DISPLAY_FIELD(s32, 0x10) = 9;
    DISPLAY_FIELD(s32, 0x14) = 9;
    DISPLAY_FIELD(u8 *, 0x10E0) = AT(list2C2C);
    ResetMicrogameRuntime(AT(runtime), NextMicrogameRandomValue(&gRandom));
    SetRuntimeTempo(AT(runtime), gPlayTempo);
    switch (gPlayMode) {
    case PLAY_MODE_SETS:
    case PLAY_MODE_SETS_TO_BOSS:
        switch (gPlayRoundRule) {
        default:
            break;
        case 0:
            DISPLAY_FIELD(s16, 0x1180) = 0xBE;
            DISPLAY_FIELD(s16, 0x1182) = 0xBF;
            break;
        case 1:
            DISPLAY_FIELD(s16, 0x1180) = 0xC0;
            DISPLAY_FIELD(s16, 0x1182) = 0xC1;
            break;
        case 2:
            DISPLAY_FIELD(s16, 0x1180) = 0xC2;
            DISPLAY_FIELD(s16, 0x1182) = 0xC3;
            break;
        case 3:
            DISPLAY_FIELD(s16, 0x1180) = 0xC4;
            DISPLAY_FIELD(s16, 0x1182) = 0xC5;
            break;
        case 4:
            DISPLAY_FIELD(s16, 0x1180) = 0xC6;
            DISPLAY_FIELD(s16, 0x1182) = 0xC7;
            break;
        }
        break;
    case PLAY_MODE_SLOT_8:
        if (*(&target_021e763c + gSaveManagerHigh.unknown28b54) == 0) {
            DISPLAY_FIELD(s16, 0x1180) = -1;
            DISPLAY_FIELD(s16, 0x1182) = -1;
        }
        break;
    }
    SetRomDirectory(DIR_PLAY);
    LoadPaletteFileForTarget(gPalettes, 0x38, FILE_SPRITE_COLORS, 0);
    SetRomDirectory(DIR_SHOP);
    LoadObjCharFile(0x30, FILE_SHELF_TILES, 0x18000, 1);
    if (gPlayMode != PLAY_MODE_7) {
        play->sprites[PLAY_SPRITES_ROUND_BUTTONS].files[0] = LoadCellBankFile(AT(sprites[PLAY_SPRITES_ROUND_BUTTONS].cells), FILE_SHELF_CELLS, 0);
        play->sprites[PLAY_SPRITES_ROUND_BUTTONS].files[1] = LoadAnimationBankFile(AT(sprites[PLAY_SPRITES_ROUND_BUTTONS].animations), FILE_SHELF_ANIMATIONS, 0);
    }
    stepReceiver = play;
    if (play != NULL) {
        stepReceiver = play->control;
    }
    play->stepList.receiver = stepReceiver;
    AddDisplayChild(AT(control), AT(stepList));
    AddDisplayChild(AT(control), AT(list2C2C));
    AddDisplayChild(AT(control), AT(pauseMenu));
    AddDisplayChild(AT(control), AT(gameOverPanel));
    AddDisplayChild(AT(control), AT(scorePanel));
    AddDisplayChild(AT(control), AT(list262C));
    if ((gPlayMode == PLAY_MODE_SETS) || (gPlayMode == PLAY_MODE_SETS_TO_BOSS)) {
        AddDisplayChild(AT(control), AT(openingList));
    }
    if ((gPlayMode != PLAY_MODE_UNTIL_WON) && (gPlayMode != PLAY_MODE_11)) {
        AddDisplayChild(AT(control), AT(pauseButton));
    }
    AddDisplayChild(AT(control), AT(fade));
    if ((gPlayMode == PLAY_MODE_SETS) || (gPlayMode == PLAY_MODE_SETS_TO_BOSS)) {
        picture = 5;
        switch (gPlayMode) {
        case PLAY_MODE_PLAYLIST:
        case PLAY_MODE_5:
        case PLAY_MODE_UNTIL_WON:
        case PLAY_MODE_7:
        case PLAY_MODE_SLOT_8:
        case PLAY_MODE_SLOT_9:
        case PLAY_MODE_11:
            break;
        case PLAY_MODE_TEMPO_RISE:
            break;
        case PLAY_MODE_SINGLE:
        case PLAY_MODE_SETS:
        case PLAY_MODE_SETS_TO_BOSS:
            switch (gPlayRoundRule) {
            default:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 17:
                picture = 6;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                picture = 1;
                break;
            case 5:
            case 14:
            case 18:
                picture = 6;
                break;
            case 6:
            case 15:
            case 19:
                picture = 7;
                break;
            case 7:
            case 16:
            case 20:
                picture = 8;
                break;
            }
            break;
        case PLAY_MODE_THREE:
            picture = 4;
            break;
        }
        listReceiver = play;
        if (play != NULL) {
            listReceiver = play->control;
        }
        play->openingList.receiver = listReceiver;
        play->openingList.step.words[0] = STEP_WORD(PLAY_STEP_12, 0);
        play->openingList.step.words[1] = STEP_WORD(PLAY_STEP_12, 1);
        /* Keyframes (motion, time, animation, x, y, more): the list scrolls
         * the stage picture in; the shuffle and mix sets swing three
         * pictures past first. */
        switch (gPlayRoundRule) {
        default:
            PushShownMotionKeyframe(LIST_MOTION(openingList), 0, -1, 0, 0x180, 1);
            PushShownMotionKeyframe(LIST_MOTION(openingList), 0x118, -1, 0, 0x180, 1);
            PushShownMotionKeyframe(LIST_MOTION(openingList), 0x12E, -1, 0, 0x90, 1);
            PushShownMotionKeyframe(AT(openingPictures[0].motion), 0, -1, 0, 0, 0);
            PushShownMotionKeyframe(AT(openingPictures[0].motion), 0xBE, -1, 0, 0, 1);
            PushShownMotionKeyframe(AT(openingPictures[0].motion), 0xDC, -1, 0xC8, 0, 0);
            PushShownMotionKeyframe(AT(openingPictures[0].motion), 0xE6, picture, -0xC8, 0, 1);
            PushShownMotionKeyframe(AT(openingPictures[0].motion), 0x104, -1, 0, 0, 0);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0, -1, 0xC8, 0, 0);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0x96, -1, 0xC8, 0, 1);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0xB4, -1, 0, 0, 1);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0xBE, -1, 0, 0, 1);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0xDC, -1, 0xC8, 0, 0);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0xE6, 0xA, -0xC8, 0, 1);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0x104, -1, 0, 0, 0);
            PushShownMotionKeyframe(AT(openingPictures[4].motion), 0x118, 0, 0, 0, 0);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            PushShownMotionKeyframe(LIST_MOTION(openingList), 0, -1, 0, 0x180, 1);
            PushShownMotionKeyframe(LIST_MOTION(openingList), 0x94, -1, 0, 0x180, 1);
            PushShownMotionKeyframe(LIST_MOTION(openingList), 0xB4, -1, 0, 0, 1);
            break;
        }
        SetSpriteAnimParams(AT(openingPictures[1]), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].cells), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].animations), 0);
        PICTURE_TARGET(1) = 0x28;
        SetSpriteAnimationIndex(AT(openingPictures[1].image), picture);
        play->openingPictures[1].x = 0x80;
        play->openingPictures[1].y = -0x3C;
        AddDisplayChild(AT(openingList), AT(openingPictures[1]));
        SetSpriteAnimParams(AT(openingPictures[0]), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].cells), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].animations), 0);
        PICTURE_TARGET(0) = 0x18;
        SetSpriteAnimationIndex(AT(openingPictures[0].image), 1);
        play->openingPictures[0].x = 0x80;
        play->openingPictures[0].y = -0xFC;
        AddDisplayChild(AT(openingList), AT(openingPictures[0]));
        switch (gPlayRoundRule) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        default:
            SetSpriteAnimParams(AT(openingPictures[4]), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].cells), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].animations), 0);
            PICTURE_TARGET(4) = 0x18;
            SetSpriteAnimationIndex(AT(openingPictures[4].image), 9);
            play->openingPictures[4].x = 0x80;
            play->openingPictures[4].y = -0xEF;
            AddDisplayChild(AT(openingList), AT(openingPictures[4]));
            SetSpriteAnimParams(AT(openingPictures[3]), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].cells), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].animations), 0);
            PICTURE_TARGET(3) = 0x28;
            SetSpriteAnimationIndex(AT(openingPictures[3].image), 3);
            play->openingPictures[3].x = 0x80;
            play->openingPictures[3].y = -0xA;
            AddDisplayChild(AT(openingList), AT(openingPictures[3]));
            SetSpriteAnimParams(AT(openingPictures[2]), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].cells), *(s32 *)AT(sprites[PLAY_SPRITES_SETS].animations), 0);
            PICTURE_TARGET(2) = 0x18;
            SetSpriteAnimationIndex(AT(openingPictures[2].image), 3);
            play->openingPictures[2].x = 0x80;
            play->openingPictures[2].y = -0xCA;
            AddDisplayChild(AT(openingList), AT(openingPictures[2]));
            break;
        }
        for (half = 0; half < 2; half++) {
            cartridge = 0;
            halfOffset = half * (CARTRIDGES * PLAY_BUTTON_SIZE);
            buttons = AT(cartridges) + halfOffset;
            controlBase = ((u8 *)play) + 0x3C; /* + 0x7000: openingList */
            halfBase = ((u8 *)play) + halfOffset;
            surfaceBase = ((u8 *)play) + 0x2000; /* + 0x500: sprites[PLAY_SPRITES_ROUND_BUTTONS].cells */
            slot = 0;
            do {
                offset = cartridge * PLAY_BUTTON_SIZE;
                widget = halfBase + offset;
                receiver = play;
                if (play != NULL) {
                    receiver = play->control;
                }
                *(void **)(widget + CARTRIDGE_FIELD(receiver)) = receiver;
                button = (MenuSprite *)(buttons + offset);
                SetSpriteAnimParams(button, *(s32 *)(surfaceBase + 0x500), 0, 0x300);
                *(signed char *)(widget + CARTRIDGE_FIELD(id)) = cartridge;
                button->attributes = (button->attributes & ~SCENE_SPRITE_PRIORITY_MASK) | 0x400;
                if (half == 0) {
                    side = 0x20;
                } else {
                    side = 0x10;
                }
                *(s16 *)(widget + CARTRIDGE_FIELD(target)) = (side | GRAPHICS_OBJ);
                SetControlVisibility(buttons + offset, 0);
                AddDisplayChild(controlBase + 0x7000, buttons + offset);
                *(void **)(widget + CARTRIDGE_FIELD(parent)) = 0;
                copy = ((u8 *)play) + offset;
                cartridge += 1;
                adjust = STEP_WORD(PLAY_STEP_22, 1) - PLAY_CALLBACK_ADJUST;
                *(s32 *)(copy + CARTRIDGE_FIELD(done)) = STEP_WORD(PLAY_STEP_22, 0);
                *(s32 *)(copy + CARTRIDGE_FIELD(done) + 4) = adjust;
            } while (cartridge < CARTRIDGES);
        }
        ROUND_BUTTON_COUNT = 0;
        release = 0x18;
        landed = 0x30;
        switch (gPlaySet) {
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
loop_222:
            if (slot < PLAY_ROUND_SET_GAMES) {
                if (ROUND_BUTTON_COUNT < CARTRIDGES) {
                    if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_BUILTIN, (gPlaySet * PLAY_ROUND_SET_GAMES) + slot) != 0) {
                        entry = ROUND_BUTTON_COUNT * PLAY_BUTTON_SIZE;
                        DropSetCartridge(play, AT(cartridges) + entry, AT(cartridges[CARTRIDGES]) + entry, header, release, landed);
                        release = NEXT_RELEASE(slot);
                        landed = (u16) (release + CARTRIDGE_FALL);
                        ROUND_BUTTON_COUNT += 1;
                    }
                    slot += 1;
                    goto loop_222;
                }
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
loop_229:
            if ((slot < PLAY_ROUND_SET_GAMES) && (ROUND_BUTTON_COUNT < CARTRIDGES)) {
                if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_SAVED, ((gPlaySet - 9) * PLAY_ROUND_SET_GAMES) + slot) != 0) {
                    entry = ROUND_BUTTON_COUNT * PLAY_BUTTON_SIZE;
                    DropSetCartridge(play, AT(cartridges) + entry, AT(cartridges[CARTRIDGES]) + entry, header, release, landed);
                    release = NEXT_RELEASE(slot);
                    landed = (u16) (release + CARTRIDGE_FALL);
                    ROUND_BUTTON_COUNT += 1;
                }
                slot += 1;
                goto loop_229;
            }
            break;
        }
        if (gPlaySet <= 0x13) {
            if (gPlaySet < 0x13) {
                if (gPlaySet <= 8) {
                    setGroup = gPlaySet - 5;   /* sets 5-8, as 18-21: built-in games of all stages */
                    if (setGroup >= 0) {
                        switch (setGroup) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                            break;
                        }
                        goto all_builtin;
                    }
                } else if (gPlaySet != 0x12) {

                } else {
                    goto all_builtin;
                }
            } else {
                goto all_builtin;
            }
        } else if (gPlaySet <= 0x14) {
            if (gPlaySet != 0x14) {

            } else {
                goto all_builtin;
            }
        } else if (gPlaySet == 0x15) {
all_builtin:
            slot = 0;
loop_252:
            if ((slot < PLAY_ROUND_BUILTIN_GAMES) && (ROUND_BUTTON_COUNT < CARTRIDGES)) {
                if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_BUILTIN, slot) != 0) {
                    entry = ROUND_BUTTON_COUNT * PLAY_BUTTON_SIZE;
                    DropSetCartridge(play, AT(cartridges) + entry, AT(cartridges[CARTRIDGES]) + entry, header, release, landed);
                    entry = ROUND_BUTTON_COUNT;
                    release = NEXT_RELEASE(entry);
                    ROUND_BUTTON_COUNT += 1;
                    landed = (u16) (release + CARTRIDGE_FALL);
                }
                slot += 1;
                goto loop_252;
            }
        }
        ownSet = gPlaySet - 0xE;
        switch (ownSet) {        /* sets 14-21: then the games on the shelves */
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            slot = 0;
loop_270:
            if ((slot < PLAY_ROUND_BUILTIN_GAMES) && (ROUND_BUTTON_COUNT < CARTRIDGES)) {
                if (LoadCreationHeader(&gSaveManager, header, SAVE_KIND_GAME, PLAY_ROUND_SAVED, slot) != 0) {
                    entry = ROUND_BUTTON_COUNT * PLAY_BUTTON_SIZE;
                    DropSetCartridge(play, AT(cartridges) + entry, AT(cartridges[CARTRIDGES]) + entry, header, release, landed);
                    count = ROUND_BUTTON_COUNT;
                    release = NEXT_RELEASE(count);
                    ROUND_BUTTON_COUNT += 1;
                    landed = (u16) (release + CARTRIDGE_FALL);
                }
                slot += 1;
                goto loop_270;
            }
            break;
        }
    }
    fadeReceiver = play;
    if (play != NULL) {
        fadeReceiver = play->control;
    }
    play->fade.receiver = fadeReceiver;
    play->fade.flag21 = 1;
    if (gPlayMode == PLAY_MODE_SINGLE) {
        StartDisplayFade(AT(fade), 1, 1, 1, 1);
    } else {
        StartDisplayFade(AT(fade), 1, 0x10, 1, 1);
    }
    ResetPlayRoundList(AT(rounds));
    play->rounds.scene = play;
    SetRomDirectory(DIR_COMMON);
    play->buffer41214 = LoadFile(FILE_FONT_24, 0);
    NNS_G2dFontInitAuto(AT(fontLarge), play->buffer41214);
    play->buffer41220 = LoadFile(FILE_FONT_16, 0);
    NNS_G2dFontInitAuto(AT(fontSmall), play->buffer41220);
    ((MicrogamePlayScene *)play)->setUp();
    StartPlayOpening(play);
    if ((gPlayMode == PLAY_MODE_SETS) && (gPlaySet == PLAY_SET_MUSIC_CUES)) {
        AllocSoundHeaps(gSound);
        LoadSoundGroupIntoHeap(gSound, 1, 0x26);
    }
}
