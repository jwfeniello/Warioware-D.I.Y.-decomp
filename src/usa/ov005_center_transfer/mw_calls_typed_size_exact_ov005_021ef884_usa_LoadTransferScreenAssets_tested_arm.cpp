/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferScreenAssets ov005_021ef884_usa_LoadTransferScreenAssets
#define SetRomDirectory target_0200136c
#define LoadPaletteFile target_02007a58
#define LoadObjCharFile target_0200aff0
#define GetPaletteIndexForTarget target_02007eb0
#define gPalettes target_021a0a6c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTransferColumnTiles target_021f0bf0
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ShowPromptPlain target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
/* NAMES END */
#include "generated/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[], target_02205e38;
void ConfigureTransferPrompt(u8 *, int, int, MemberCallbackRecord),
    StartTransferPromptAction(u8 *, MemberCallbackRecord),
    ShowTransferMenuPrompt(u8 *, int, u8 *, u8 *),
    ShowPromptPlain(u8 *, u8 *, MemberCallbackRecord), PlaySoundEffect(u8 *, int),
    RequestTransferChannelItem(u8 *, u8), QueueTransferChannelRequest(u8 *, int, u8 *, int);
u8 *SelectTransferDialogSprites(u8 *, int);
}
extern "C" {
extern u8 gPalettes[], target_022082b4[], target_022082f0[], target_02208474[], target_02208310[],
    target_02208484[], target_022082d0[], target_02208494[], target_02208354[], target_022084a4[],
    target_022084b8[];
void SetRomDirectory(u8 *), LoadPaletteFile(u8 *, u8 *, int),
    LoadCharacterGraphicsFile(int, u8 *, int, int), LoadObjCharFile(int, u8 *, int, int),
    LoadTransferColumnTiles(u8 *);
int GetPaletteIndexForTarget(int);
}

extern "C" void LoadTransferScreenAssets(u8 *s, int show, int reset) {
    u8 *table;
    SetRomDirectory(target_022082b4);
    int entering = 0;
    if (show && reset)
        entering = 1;
    int hide = !show;
    int leaving = 0;
    if (hide) {
        if (!reset)
            leaving = 1;
    }
    s[0x25f5] = !leaving;
    table = gPalettes;
    u8 *path = (!show) ? target_022082f0 : target_02208474;
    LoadPaletteFile(table + GetPaletteIndexForTarget(20) * 12, path, 0);
    if (entering || leaving)
        LoadCharacterGraphicsFile(20, leaving ? target_02208310 : target_02208484, 0, 1);
    path = (!show) ? target_022082d0 : target_02208494;
    LoadPaletteFile(table + GetPaletteIndexForTarget(24) * 12, path, 0);
    if (entering || leaving)
        LoadObjCharFile(16, leaving ? target_02208354 : target_022084a4, 0, 1);
    if (show)
        LoadObjCharFile(16, target_022084b8, 0xe280, 0);
    if (show)
        LoadTransferColumnTiles(s);
    SetRomDirectory(target_022082b4);
}