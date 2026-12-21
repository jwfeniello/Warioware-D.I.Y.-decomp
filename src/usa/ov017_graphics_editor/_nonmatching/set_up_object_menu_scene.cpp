/* WarioWare D.I.Y., ARM946E-S. Scene init routine (ov017). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(...);

extern "C" void ReleaseObjectMenuResources(...);
extern "C" void InitializeScenePromptControls(...);
extern "C" void LoadMessageBank(...);
extern "C" s32 GetMessageString(...);
extern "C" void ResetScreenSettings(...);
extern "C" void ApplyDisplaySettings(...);
extern "C" void SetRomDirectory(...);
extern "C" void SetTilemapFormatAndSize(...);
extern "C" void LoadScreenTilemap(...);
extern "C" void LoadPaletteFileForTarget(...);
extern "C" void LoadCharacterGraphicsFile(...);
extern "C" void LoadObjCharFile(...);
extern "C" void FillTilemapRange(...);
extern "C" void FreeHeapLocked(...);
extern "C" s32 LoadCellBankFile(...);
extern "C" s32 LoadAnimationBankFile(...);
extern "C" void LoadCanvasCharFileWithFormat(...);
extern "C" void ClearVramTile(...);
extern "C" void AttachSpriteWidgetToVector(...);
extern "C" void SetDiagonalSlideOutMotion(...);
extern "C" void SetSlideInFromRight(...);
extern "C" void SetSlideInFromBottom(...);
extern "C" void SetSlideInFromLeft(...);
extern "C" void SetControlVisibility(...);
extern "C" void AddDisplayChild(...);
extern "C" void SetSpriteAnimParams(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void ClearMotion(...);
extern "C" void PushShownMotionKeyframe(...);
extern "C" void SetEntryAnimation(...);
extern "C" s32 ResumeTutorialScript(...);
extern "C" void SetUpSceneBalloon(...);
extern "C" void HideMask(...);
extern "C" void SetUpEventProcSprite(...);
extern "C" void LoadKeyboard(...);
extern "C" void StartSceneHelpText(...);
extern "C" void InitCanvasSurface(...);
extern "C" s32 GetGameBackground(...);
extern "C" void WritePackedTileRegion(...);
extern "C" void SetTileLayer(...);
extern "C" void DrawWorkCreationTitle(...);
extern "C" void ShowObjectNameLabel(...);
extern "C" void HideLockedArtButtons(...);
extern "C" void ResetKeyboardResult(...);
extern "C" s32 GetObjectName(...);
extern "C" void SetKeyboardOriginalText(...);
extern "C" void SetUpObjectNameEditor(...);
extern "C" void JumpObjectMotionToStart(...);
extern "C" void OpenObjectFrameEditor(...);
extern "C" void UpdateObjectMenuButtons(...);
extern "C" void JumpObjectMotionToEnd(...);
extern "C" void HideHelpTextLayer(...);
extern "C" void PlayMotionWithCallback(...);
extern "C" void StartDisplayFade(...);
extern "C" s32 strcmp(...);
extern "C" void LoadScreenSoundGroup(...);
extern "C" s32 IsSaveFlag2ClearOrEditLocked(...);
extern "C" void PlayMusicOnce(...);

extern "C" u8 gMessageBank[];
extern "C" u8 gScreens[];
extern "C" s32 gEditLock;
extern "C" s32 gGraphicsMenuObject;
extern "C" s32 gGraphicsObjectExisted;
extern "C" u8 *gSaveWriteRecord;
extern "C" u8 gObjectMenuDirectory[];
extern "C" u8 target_021a0af8[];
extern "C" u8 str_GTOECanvas_NSCR[];
extern "C" u8 gPalettes[];
extern "C" u8 str_GTOEB_NCLR[];
extern "C" u8 str_GTOEO_NCLR[];
extern "C" u8 str_GTOEB_NCGR_P[];
extern "C" u8 str_GTOEO_NCGR_P[];
extern "C" u8 gBgLayers[];
extern "C" u8 gMainBg1[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 target_021a0b20[];
extern "C" u8 gSubBg1[];
extern "C" u8 target_021a0b48[];
extern "C" u8 gSubBg3[];
extern "C" u8 str_GTOE_NCER_P[];
extern "C" u8 str_GTOE_NANR_P[];
extern "C" u8 str_Menu_Misc_02206d10[];
extern "C" u8 str_MBaseBWindow0_NCGR_02206d1c[];
extern "C" u8 str_MBaseOCanvasBg_NCGR_P_02206d30[];
extern "C" u8 str_MBaseWindow0_NSCR_02206d48[];
extern "C" u8 str_MBaseWindow1_NSCR_02206d5c[];
extern "C" u8 str_MBaseWindow2_NSCR_02206d70[];
extern "C" u8 str_MBasePoint0_NSCR_02206d84[];
extern "C" u8 str_MBasePoint1_NSCR_02206d98[];
extern "C" u8 target_02205da4[];
extern "C" u8 target_02206424[];
extern "C" u8 target_02206024[];
extern "C" u8 target_02205be4[];
extern "C" u8 SetUpObjectMenuScene_data_0220128c[];
extern "C" u8 SetUpObjectMenuScene_data_0220154c[];
extern "C" u8 SetUpObjectMenuScene_data_022010cc[];
extern "C" u8 SetUpObjectMenuScene_data_0220118c[];
extern "C" u8 SetUpObjectMenuScene_data_0220120c[];
extern "C" u8 SetUpObjectMenuScene_data_0220134c[];
extern "C" u8 SetUpObjectMenuScene_data_0220144c[];
extern "C" u8 SetUpObjectMenuScene_data_0220110c[];
extern "C" u8 target_02205524[];
extern "C" u8 SetUpObjectMenuScene_data_0220114c[];
extern "C" u8 gNoCallback[];
extern "C" u8 gSound[];

#define P(o) (s + (o))
#define W(o) (*(s32 *)(s + (o)))
#define H(o) (*(u16 *)(s + (o)))
#define B(o) (*(u8 *)(s + (o)))
#define GW(g, o) (*(s32 *)((g) + (o)))
#define SUB38 (s != 0 ? s + 0x38 : (u8 *)0)
#define RES0 W(0x24d0)
#define RES1 W(0x24d4)
#define LOAD_ANIM(a, b, c, d) AttachSpriteWidgetToVector(P(a), P(b), c, d, SUB38, RES0, RES1, 0)
#define VCALL(obj, off) (*(VFn *)(*(u8 **)(obj) + (off)))

/* Sets up the object screen: loads its messages, graphics and backgrounds,
 * builds the sprites of its panels and shows the object with the animation
 * chosen last, or the name screen for a new object. */
extern "C" void SetUpObjectMenuScene(u8 *s)
{
    u8 *g;
    s32 i;
    s32 j;
    s32 flag;
    s32 r;

    ReleaseObjectMenuResources(s);
    InitializeScenePromptControls(s);
    LoadMessageBank(gMessageBank, 0x10);
    LoadMessageBank(gMessageBank, 0x11);
    LoadMessageBank(gMessageBank, 0xe);
    LoadMessageBank(gMessageBank, 0xf);
    ResetScreenSettings(gScreens);
    g = gScreens;
    GW(g, 0x130) = 0;
    GW(g, 0x138) = 0x1b;
    GW(g, 0x190) = 1;
    GW(g, 0x14c) = 1;
    GW(g, 0x158) = 4;
    GW(g, 0x188) = 5;
    if (gEditLock == 1) {
        GW(g, 0x138) = 0x1b & ~2;
    }
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(gObjectMenuDirectory);
    SetTilemapFormatAndSize(target_021a0af8, 1, 0);
    LoadScreenTilemap(P(0x2654), str_GTOECanvas_NSCR, 0, 0);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_GTOEB_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x38, str_GTOEO_NCLR, 0);
    LoadCharacterGraphicsFile(0x34, str_GTOEB_NCGR_P, 0, 1);
    LoadObjCharFile(0x30, str_GTOEO_NCGR_P, 0, 1);
    for (i = 0; i < 8; i++) {
        gBgLayers[0x10 + i * 0x14] = 1;
    }
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(gSubBg1, 0);
    FillTilemapRange(target_021a0b48, 0);
    FillTilemapRange(gSubBg3, 0);
    if (W(0x24c8) != 0) {
        FreeHeapLocked(W(0x24c8));
        W(0x24c8) = 0;
    }
    if (W(0x24cc) != 0) {
        FreeHeapLocked(W(0x24cc));
        W(0x24cc) = 0;
    }
    W(0x24c8) = LoadCellBankFile(P(0x24d0), str_GTOE_NCER_P, 1);
    W(0x24cc) = LoadAnimationBankFile(P(0x24d4), str_GTOE_NANR_P, 1);
    SetRomDirectory(str_Menu_Misc_02206d10);
    LoadCanvasCharFileWithFormat(P(0x24d8), str_MBaseBWindow0_NCGR_02206d1c, 0, 0);
    LoadCanvasCharFileWithFormat(P(0x25a0), str_MBaseOCanvasBg_NCGR_P_02206d30, 0, 1);
    LoadScreenTilemap(P(0x25f0), str_MBaseWindow0_NSCR_02206d48, 0, 0);
    LoadScreenTilemap(P(0x2604), str_MBaseWindow1_NSCR_02206d5c, 0, 0);
    LoadScreenTilemap(P(0x2618), str_MBaseWindow2_NSCR_02206d70, 0, 0);
    LoadScreenTilemap(P(0x262c), str_MBasePoint0_NSCR_02206d84, 0, 0);
    LoadScreenTilemap(P(0x2640), str_MBasePoint1_NSCR_02206d98, 0, 0);
    ClearVramTile(0x25, 0);

    LOAD_ANIM(0x2678, 0x2750, target_02205da4, 0xa);
    LOAD_ANIM(0x35b0, 0x3688, target_02206424, 0x22);
    LOAD_ANIM(0x6768, 0x6840, target_02206024, 0x10);
    LOAD_ANIM(0x7f40, 0x8018, target_02205be4, 7);
    LOAD_ANIM(0x8a28, 0x8b00, SetUpObjectMenuScene_data_0220128c, 3);
    LOAD_ANIM(0x8f50, 0x9028, SetUpObjectMenuScene_data_0220154c, 6);
    LOAD_ANIM(0x98c8, 0x99a0, SetUpObjectMenuScene_data_022010cc, 1);
    LOAD_ANIM(0x9b10, 0x9be8, SetUpObjectMenuScene_data_0220118c, 2);
    LOAD_ANIM(0x9ec8, 0x9fa0, SetUpObjectMenuScene_data_0220120c, 2);
    LOAD_ANIM(0xa280, 0xa358, SetUpObjectMenuScene_data_0220134c, 4);
    LOAD_ANIM(0xa918, 0xa9f0, SetUpObjectMenuScene_data_0220144c, 4);
    LOAD_ANIM(0xf030, 0xf108, SetUpObjectMenuScene_data_0220110c, 1);

    SetDiagonalSlideOutMotion(P(0x2750), 0x20);
    SetSlideInFromRight(P(0x28c0), 0x30);
    SetSlideInFromRight(P(0x2a30), 0x30);
    SetSlideInFromBottom(P(0x2ba0), 0x20);
    SetSlideInFromBottom(P(0x2d10), 0x20);
    SetSlideInFromBottom(P(0x2e80), 0x20);
    SetSlideInFromBottom(P(0x2ff0), 0x20);
    SetSlideInFromRight(P(0x3160), 0x30);
    SetSlideInFromLeft(P(0x32d0), 0x30);
    SetSlideInFromLeft(P(0x3440), 0x30);
    *(u8 **)P(0x67c0) = SUB38;
    SetControlVisibility(P(0x6768), 0);

    for (i = 0; i < 4; i++) {
        u8 *group = P(0xc490) + i * 0xd8;
        s32 o = i * 0x170;
        u8 *a;
        u8 *b;
        u8 *c;
        u8 *base;
        u8 *row;

        AddDisplayChild(P(0xc3b8), group);
        a = P(0xc7f0) + o;
        SetSpriteAnimParams(a, RES0, RES1, 0);
        b = P(0xcdb0) + o;
        SetSpriteAnimParams(b, RES0, RES1, 0);
        c = P(0xd370) + o;
        SetSpriteAnimParams(c, RES0, RES1, 0);
        H(o + 0xc95c) = 0x28;
        H(o + 0xcf1c) = 0x28;
        H(o + 0xd4dc) = 0x28;
        SetSpriteAnimationIndex(a + 0xc8, 0x3a);
        SetSpriteAnimationIndex(c + 0xc8, (s16)(i + 0xa5));
        H(o + 0xc804) = 5;
        H(o + 0xd384) = 5;
        AddDisplayChild(group, a);
        AddDisplayChild(group, b);
        AddDisplayChild(group, c);
        base = P(0xd930) + i * 0x5c0;
        row = s + i * 0x5c0;
        for (j = 0; j < 4; j++) {
            s32 q = j * 0x170;
            u8 *e = base + q;
            SetSpriteAnimParams(e, RES0, RES1, 0);
            *(u16 *)(row + q + 0xda9c) = 0x28;
            SetSpriteAnimationIndex(e + 0xc8, (s16)(j + 0x86));
            AddDisplayChild(group, e);
        }
    }

    H(0x8c64) = (u16)((H(0x8c64) & ~0xc00) | 0x400);
    g = target_02205524;
    W(0x8e54) = GW(g, 0x2e8);
    W(0x8e58) = GW(g, 0x2ec) - 0x70;
    W(0x8e6c) = GW(g, 0x2e0);
    W(0x8e70) = GW(g, 0x2e4) - 0x70;
    W(0x8e74) = GW(g, 0x2d8);
    W(0x8e78) = GW(g, 0x2dc) - 0x70;

    for (i = 0; i < 4; i++) {
        s32 o = i * 0x170;
        u8 *a = P(0xb3e8) + o;
        u8 *e;

        SetSpriteAnimParams(a, RES0, RES1, 0);
        SetSpriteAnimationIndex(a + 0xc8, (s16)(i + 0xa5));
        H(o + 0xb554) = 0x28;
        AddDisplayChild(P(0xafb0), P(0xb088) + i * 0xd8);
        AddDisplayChild(P(0xb088) + i * 0xd8, a);
        SetSpriteAnimParams(P(0xb9a8), RES0, RES1, 0);
        SetSpriteAnimationIndex(P(0xba70), 0x55);
        H(0xbb14) = 0x28;
        AddDisplayChild(P(0xafb0), P(0xb9a8));
        SetSpriteAnimParams(P(0xbb18), RES0, RES1, 0);
        SetSpriteAnimationIndex(P(0xbbe0), 0x3a);
        H(0xbc84) = 0x28;
        AddDisplayChild(P(0xafb0), P(0xbb18));
        e = P(0xbc88) + o;
        SetSpriteAnimParams(e, RES0, RES1, 0);
        SetSpriteAnimationIndex(e + 0xc8, (s16)(i + 0x7a));
        H(o + 0xbdf4) = 0x28;
        H(o + 0xbc9c) = (u16)(i * 0xb + 0x29);
        H(o + 0xbc9e) = 0x1a;
        AddDisplayChild(P(0xafb0), e);
    }

    *(u8 **)P(0xb008) = SUB38;
    g = target_02205524;
    W(0xb00c) = GW(g, 0x2d0);
    W(0xb010) = GW(g, 0x2d4) - 0x70;
    SetSpriteAnimParams(P(0xc248), RES0, RES1, 0);
    H(0xc3b4) = 0x28;
    H(0xc25c) = 0x38;
    H(0xc25e) = 7;
    AddDisplayChild(P(0xafb0), P(0xc248));

    for (i = 0; i < 2; i++) {
        u8 *e = P(0x9028) + (i + 1) * 0x170;
        ClearMotion(e + 0x24);
        PushShownMotionKeyframe(e + 0x24, 0, -1, 0x48, 0, 4);
        PushShownMotionKeyframe(e + 0x24, 8, -1, 0, 0, 0);
    }

    SetEntryAnimation(P(0x9758), 0, gEditLock);
    *(u8 **)P(0x9b68) = SUB38;
    *(u8 **)P(0x9f20) = SUB38;
    *(u8 **)P(0xa2d8) = SUB38;
    *(u8 **)P(0xf830) = SUB38;
    B(0xf7f9) = (u8)((B(0xf7f9) & ~1) | 1);
    AddDisplayChild(P(0x38), P(0x7f40));
    AddDisplayChild(P(0x38), P(0x35b0));
    AddDisplayChild(P(0x38), P(0x2678));
    AddDisplayChild(P(0x38), P(0xafb0));
    AddDisplayChild(P(0x38), P(0x6768));
    AddDisplayChild(P(0x38), P(0x8a28));
    AddDisplayChild(P(0x38), P(0xc3b8));
    AddDisplayChild(P(0x38), P(0xf030));
    AddDisplayChild(P(0x38), P(0x8f50));
    AddDisplayChild(P(0x38), P(0x98c8));
    AddDisplayChild(P(0x38), P(0x9b10));
    AddDisplayChild(P(0x38), P(0x9ec8));
    AddDisplayChild(P(0x38), P(0xa280));
    AddDisplayChild(P(0x38), P(0xa918));
    AddDisplayChild(P(0x38), P(0xc84));
    AddDisplayChild(P(0x38), P(0xfbd8));
    AddDisplayChild(P(0x38), P(0x19c));
    AddDisplayChild(P(0x38), P(0xf278));
    AddDisplayChild(P(0x38), P(0xedc));
    AddDisplayChild(P(0x38), P(0xf3e8));
    AddDisplayChild(P(0x38), P(0xf7d8));
    AddDisplayChild(P(0x38), P(0xf8b4));

    if (ResumeTutorialScript(P(0xf8b4)) != 0) {
        SetUpSceneBalloon(s);
        HideMask(P(0xf3e8));
        *(u8 **)P(0xf440) = SUB38;
        SetSpriteAnimParams(P(0xf278), RES0, RES1, 0);
        VCALL(P(0xf278), 0x38)(P(0xf278), SetUpObjectMenuScene_data_0220114c, SUB38);
        SetControlVisibility(P(0xf278), 0);
        B(0xf290) = 1;
        SetUpEventProcSprite(P(0xf8b4), RES0, RES1, 0, 0x29);
        *(u8 **)P(0xf90c) = SUB38;
        *(u8 **)P(0xf9cc) = P(0xf7d8);
        *(u8 **)P(0xf9d0) = P(0xedc);
        *(u8 **)P(0xf9d4) = P(0xf278);
        *(u8 **)P(0xf9d8) = P(0xf3e8);
        *(u8 **)P(0xf9c8) = P(0x19c);
        *(u8 **)P(0xf9c4) = P(0x2604);
        H(0xf98c) = 0x200;
        g = target_02205524;
        W(0xfb94) = GW(g, 0x2c8);
        W(0xfb98) = GW(g, 0x2cc) - 0x70;
    }
    *(u8 **)P(0xfc30) = SUB38;
    B(0x1b204) = 1;
    LoadKeyboard(P(0xfbd8), 0x370, 9, 0x68, 0x34);
    StartSceneHelpText(s, 0);
    InitCanvasSurface(P(0x25c8), 0x18, 0x10);
    r = GetGameBackground(gSaveWriteRecord);
    WritePackedTileRegion(P(0x25c8), r);
    SetTileLayer(P(0x1b224), P(0x25c8), 0x27, 2);
    DrawWorkCreationTitle(P(0x95e8));
    ShowObjectNameLabel(s);
    SetSpriteAnimationIndex(P(0x9a68), gGraphicsObjectExisted == 0 ? 0x9e : 0x9f);
    HideLockedArtButtons(s);
    if (gGraphicsObjectExisted == 0) {
        ResetKeyboardResult(P(0xfbd8));
        r = GetObjectName(gSaveWriteRecord, gGraphicsMenuObject);
        SetKeyboardOriginalText(P(0xfbd8), r);
        SetUpObjectNameEditor(s);
        JumpObjectMotionToStart(P(0xc84));
    } else if (gGraphicsObjectExisted == 1) {
        OpenObjectFrameEditor(s);
        UpdateObjectMenuButtons(s);
        JumpObjectMotionToEnd(P(0x28c0));
        JumpObjectMotionToEnd(P(0x2a30));
        JumpObjectMotionToEnd(P(0x2ba0));
        JumpObjectMotionToEnd(P(0x2d10));
        JumpObjectMotionToEnd(P(0x2e80));
        JumpObjectMotionToEnd(P(0x2ff0));
        JumpObjectMotionToEnd(P(0x3160));
        JumpObjectMotionToEnd(P(0x32d0));
        JumpObjectMotionToEnd(P(0x3440));
    }
    if (gEditLock == 3) {
        VCALL(s, 0x40)(s);
        HideHelpTextLayer(s);
        PlayMotionWithCallback(P(0x99a0), 0, *(s32 *)gNoCallback, *(s32 *)(gNoCallback + 4));
        JumpObjectMotionToEnd(P(0x99a0));
    }
    StartDisplayFade(P(0xf7d8), 1, 0x10, 1, 1);
    W(0xf88c) = *(s32 *)gNoCallback;
    W(0xf890) = *(s32 *)(gNoCallback + 4);
    r = GetMessageString(gMessageBank, 0xe0022);
    g = gSaveWriteRecord;
    g[0x34] = 0;
    flag = strcmp(g + 0x1c, r) == 0;
    LoadScreenSoundGroup(gSound, flag ? 0x1b : 0x19);
    if (IsSaveFlag2ClearOrEditLocked() != 0) {
        PlayMusicOnce(gSound, flag ? 0x10f : 0x164);
    }
}
