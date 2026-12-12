/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSongEditorAfterTransfer_021ed4a0 ov018_021ed4a0_usa_RestoreSongEditorAfterTransfer_v0
#define gMusicSong target_021a2c1c
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define IsValidArchiveHeader target_0202da58
#define SetEntryAnimation target_02011960
#define SelectSoundPattern target_021f6550
#define SelectArrangementSlot target_021f6df4
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define ConfigurePromptWindow_02038514 target_02038514
#define MemCopyAsm target_020956d8
#define CopySoundRecord target_02031e70
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define DrawEditorPromptBackground target_02038ca0
#define SizePromptToText target_020388fc
#define PlaySoundEffect target_02005ba4
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define SeekKeyframeToEnd target_0200d3d8
#define InitSongArrangementScene target_021ed9a0
#define InitScorePlaybackView target_021f5fec
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdateTempoIndexDigits target_021f3698
#define SetSoundEditorMode target_021f66a4
/* NAMES END */
typedef unsigned char u8;typedef signed char s8;typedef int s32;struct Receiver{u8 base[56];};struct Parent{int entry;};struct Scene:Receiver,Parent{};typedef void(Scene::*Action)();typedef void(Parent::*Binding)();extern "C"{extern Binding target_020bfc00;extern Action target_0220a244[];extern u8 target_021a2b6b,*target_021a2bf8,*target_021a2c08,*gMusicSong,*target_021a2c20,gMessageBank[],target_021a5d24[],target_021b167e[],target_021a5e24[],target_021cad24[],target_021a2d24[];extern int target_021a2bf4,target_021a2bfc;u8*GetMessageString(u8*,int);int IsValidArchiveHeader(u8*),IsSoundPatternInactive_021ed3c8(u8*,int);void ConfigurePromptWindow_02038514(u8*,Binding,Binding),MemCopyAsm(u8*,u8*,unsigned),CopySoundRecord(u8*,u8*,int,int),ClearAndInitRecord_0202e7c0(u8*),DrawEditorPromptBackground(u8*,u8*,u8*),SizePromptToText(u8*,u8*,u8*,int,int,int,int,int),SetEntryAnimation(u8*,int,int),SetControlVisibility(u8*,int),PlaySoundEffect(u8*,int),UpdateAnimationTimer(u8*),SetSpriteAnimationIndex(u8*,int),SeekKeyframeToEnd(u8*),InitSongArrangementScene(u8*),InitScorePlaybackView(u8*),SelectSoundPattern(u8*,int),SelectArrangementSlot(u8*,int,int),UpdateSongLengthTimeDigits(u8*),UpdateTempoIndexDigits(u8*),SetSoundEditorMode(u8*,int);}

extern "C" void RestoreSongEditorAfterTransfer_021ed4a0(u8*s){    s32 chooseSlot;
    s32 found;
    s32 showPrompt;
    s32 slot;

    chooseSlot = 0;
    *(s8*)(s+0x1C9E4) = 0;
    showPrompt = 0;
    if (target_021a2b6b != 0) {
        u8*record;
        if (*(s32*)(target_021cad24+0xB0C) == 0) {record=target_021a5d24;
            if (IsValidArchiveHeader(record) != 0) {
                MemCopyAsm(target_021a2bf8, (s + 0x1C9E8), 0x19E7U);
                *(s8*)(s+0x209E8) = 1;
                CopySoundRecord(target_021a2bf8, target_021b167e, 0, target_021a2bfc);
                target_021a2c20 = target_021a2c08;
                gMusicSong = target_021a2bf8;
                target_021a2b6b = 0;
                *(s32*)(s+0x1C5CC) = 0;
                showPrompt = 1;
                ClearAndInitRecord_0202e7c0(record);
            } else {
                target_021a2c20 = target_021a2c08;
                gMusicSong = (u8 *) target_021a2bf8;
                target_021a2b6b = 0;
                *(s32*)(s+0x1C5CC) = 0;
            }
        } else if (IsValidArchiveHeader(record = target_021a5d24) != 0) {
            *(s32*)(s+0x1C5CC) = 5;
            target_021a2c20 = record;
            gMusicSong = target_021a5e24;
            target_021a2bf4 = 0;
            chooseSlot = 1;
        } else {
            target_021a2c20 = target_021a2c08;
            gMusicSong = (u8 *) target_021a2bf8;
            target_021a2b6b = 0;
            *(s32*)(s+0x1C5CC) = 0;
        }
    } else {
        target_021a2c08 = 0;
        target_021a2bf8 = 0;
        if (gMusicSong == 0) {
            target_021a2c20 = (*(u8**)(target_021cad24+0xb2c));
            gMusicSong = (*(u8**)(target_021cad24+0xb2c)) + 0x100;
        }
    }
    InitSongArrangementScene(s);
    InitScorePlaybackView(s);
    SelectSoundPattern(s, target_021a2bfc);
    SelectArrangementSlot(s, target_021a2bfc, 1);
    UpdateSongLengthTimeDigits(s);
    UpdateTempoIndexDigits(s);
    if (chooseSlot != 0) {
        SetSoundEditorMode(s, 5U);
        DrawEditorPromptBackground(s, (s + 0x24D8), GetMessageString(gMessageBank, 0x16000C));
        SeekKeyframeToEnd(s + 0xCA8);
        found = 0;
        target_021a2bf4 = 0;
        for (slot = 0; slot < *(u8*)(gMusicSong+6); slot++) {
            if (IsSoundPatternInactive_021ed3c8(*(u8 *volatile *)&gMusicSong, slot) != 0) {
                found = 1;
                target_021a2bf4 = slot;
                break;
            }
        }
        SetEntryAnimation(((target_021a2bfc * 0x170) + (s + 0xE66C)), 0, 0);
        SelectSoundPattern(s, target_021a2bf4);
        SelectArrangementSlot(s, target_021a2bf4, 1);
        SetControlVisibility(s + 0xD174, 0);
        SetControlVisibility(s + 0xD2E4, 0);
        if (found == 0) {
            SetControlVisibility(s + 0xC724, 0);
            SetControlVisibility(s + 0xDCF4, 0);
            SetControlVisibility(s + 0x12E4C, 0);
            SetControlVisibility(s + 0xDA14, 0);
            SetControlVisibility(s + 0xDB84, 0);
            SetControlVisibility(s + 0x12CDC, 0);
            SetEntryAnimation(((target_021a2bf4 * 0x170) + (s + 0xE66C)), 0, 0);
        }
    } else if (showPrompt != 0) {
        SizePromptToText(s, (s + 0x2500), GetMessageString(gMessageBank, 0x160002), 0x220, 1U, 0xB, 0xC, 0x14);
        ConfigurePromptWindow_02038514(s,static_cast<Binding>(target_0220a244[83]),target_020bfc00);
        PlaySoundEffect(s+0x25a0,35);
        *(u8*)(s+0xA854) = (u8) (*(u8*)(s+0xA854) | 0x80);
        UpdateAnimationTimer(s + 0xCB00);
        SetSpriteAnimationIndex(s + 0xCBA4, 0x192);
    }
    *(s32*)(s+0x1C600) = *(s32*)(s+0x1C5F8);
}
