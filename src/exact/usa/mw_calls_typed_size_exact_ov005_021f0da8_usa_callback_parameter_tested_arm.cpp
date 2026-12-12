/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferRecordList ov005_021f0da8_usa_callback_parameter
#define SetControlVisibility target_0200ea20
#define MemFill32_0209561c target_0209561c
#define SetMessageArg target_0200c250
#define FormatTransferNumber target_021debec
#define SetTransferSlotEnabled target_0220185c
#define ExpandTextMarkers target_0200c084
#define GetMessageString target_0200c3cc
#define GetTransferEntryCappedCounter target_021f0774
#define DrawSceneText_02201974 target_02201974
#define gMessageBank target_021a2760
#define CopyTilesWithDefault target_01ff87cc
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadTransferScreenAssets target_021ef884
#define IsTransferRecordSetEmpty target_021efa54
#define HasTransferRecordName_021efb34 target_021efb34
#define HasTransferRecordName_021efb78 target_021efb78
#define HasMatchingTransferRecord target_021efbbc
#define ParseTransferDatesInRange target_021efc30
#define ProcessLastTransferEntry target_021efc68
#define GetCappedSceneCounter target_021f08d0
#define UpdateTransferButton12Enabled target_021f1550
#define ResetTransferRecordWidgetPair target_021f15b0
#define SetTransferDialogTextForRecords target_021f15f4
#define SetTransferBrowserControlsVisibility target_021f46a4
#define ConfigureTransferSceneLayers target_021fa5b0
#define ShowTransferModePanelLayout target_021fa784
#define SetTransferPromptCallback target_021fc004
#define DisableAllTransferSlots target_0220193c
#define RefreshTransferPanelEntrySprites target_02201b00
#define SetTransferPromptEnabled target_02201bec
#define SetTransferWidgetAnimations target_022025a8
#define LoadTransferRecordData target_02202a90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

union Point { struct { s32 x, y; }; s32 w[2]; };
struct Pos { s32 x, y; Pos(s32 x_, s32 y_) : x(x_), y(y_) {} };
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
typedef void (*Method)(void *, int);

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define PT(base, o) (*(Point *)((u8 *)(base) + (o)))

extern "C" {
extern u8 target_020c94f4[];
extern u8 gMessageBank[];
extern u8 target_02204fa0[];
extern Callback target_02205238;
extern u8 target_02205fa0[];
extern u8 *target_021a2b90;
void CopyTilesWithDefault(void *, int, int);
void SetSpriteAnimationIndex(void *, int);
void ExpandTextMarkers(void *, void *);
void SetMessageArg(void *, int, char *);
void *GetMessageString(void *, int);
void SetControlVisibility(void *, int);
void MemFill32_0209561c(void *, int, int);
void FormatTransferNumber(char *, int, s32, int, int, int);
void LoadTransferScreenAssets(void *, int, int);
int IsTransferRecordSetEmpty(void *);
int HasTransferRecordName_021efb34(void *);
int HasTransferRecordName_021efb78(void *);
int HasMatchingTransferRecord(void *);
void ParseTransferDatesInRange(void *, s32 *, s32 *);
s32 ProcessLastTransferEntry(void *);
int GetTransferEntryCappedCounter(void *);
s32 GetCappedSceneCounter(void *);
void UpdateTransferButton12Enabled(void *, int);
void ResetTransferRecordWidgetPair(void *);
void SetTransferDialogTextForRecords(void *);
void SetTransferBrowserControlsVisibility(void *);
void ConfigureTransferSceneLayers(void *, int);
void ShowTransferModePanelLayout(void *, int);
void SetTransferPromptCallback(void *, int, Pos);
void SetTransferSlotEnabled(void *, int, int, int);
void DisableAllTransferSlots(void *);
void DrawSceneText_02201974(void *, void *, int, int, int, int);
void RefreshTransferPanelEntrySprites(void *, void *, Callback);
void SetTransferPromptEnabled(void *, int, int);
void SetTransferWidgetAnimations(void *, int);
void LoadTransferRecordData(void *, int, int);
}

struct Btn { u8 raw[0x170]; };
#pragma always_inline on
static inline u8 *ButtonAt(u8 *self, int i) { return self + 0x11bcc + i * 0x170; }

extern "C" void DrawTransferRecordList(u8 *self, int show, int reset, int skip) {
    if (skip != 0)
        return;
    int both = 0;
    if (show != 0 && reset != 0)
        both = 1;
    int none = 0;
    if (show == 0 && reset == 0)
        none = 1;
    if (show != 0) {
        SetTransferPromptEnabled(self, 1, 1);
        SetTransferPromptCallback(self, 1, Pos(PT(target_02205fa0, 0x2b0).x, PT(target_02205fa0, 0x2b0).y - 0x70));
        DisableAllTransferSlots(self);
        PT(self, 0x28dcc) = PT(target_02204fa0, 0x2d8);
        SetTransferSlotEnabled(self, 0xf, 1, 0);
        PT(self, 0x28de4) = PT(target_02204fa0, 0x810);
        SetTransferSlotEnabled(self, 0x12, 1, 0);
        SetTransferSlotEnabled(self, 0xf, 1, 1);
        if (reset != 0) {
            I32(self, 0x25f0) = 0;
            LoadTransferRecordData(self, 0, 1);
            u8 *g = target_021a2b90 + 0xf64;
            MemFill32_0209561c(g + 0x7c54, 0, 0x64);
            MemFill32_0209561c(g + 0xe948, 0, 0x1e);
            MemFill32_0209561c(g + 0x14b64, 0, 0x60);
            MemFill32_0209561c(g + 0x7cb8, 0, 0x64);
            MemFill32_0209561c(g + 0xe966, 0, 0x1e);
            MemFill32_0209561c(g + 0x14bc4, 0, 0x60);
        }
        UpdateTransferButton12Enabled(self, 1);
        ConfigureTransferSceneLayers(self, 1);
        ShowTransferModePanelLayout(self, 0xe);
        I32(target_020c94f4, 0xc8) = -0x20;
        I32(target_020c94f4, 0xc4) = 0;
    }
    if (none != 0) {
        I32(target_020c94f4, 0xc8) = 0;
        I32(target_020c94f4, 0xd0) = 0;
    }
    if (both != 0 || none != 0)
        LoadTransferScreenAssets(self, show, reset);
    SetControlVisibility(self + 0x6bec, none);
    SetControlVisibility(self + 0x6cc4, none);
    SetControlVisibility(self + 0x6d9c, none);
    SetTransferBrowserControlsVisibility(self);
    if (show != 0) {
        SetTransferWidgetAnimations(self, 8);
        SetControlVisibility(self + 0x11af4, 1);
        SetControlVisibility(ButtonAt(self, 0), 1);
        SetControlVisibility(&((Btn *)ButtonAt(self, 0))[1], 1);
        SetControlVisibility(self + 0x1810c, GetTransferEntryCappedCounter(self));
        *(s16 *)(self + 0x18120) = 0xdd;
        *(s16 *)(self + 0x18122) = 0x98;
        SetSpriteAnimationIndex(self + 0x181d4, 0x61);
        Method *vt = *(Method **)(self + 0x28c14);
        u8 *strings = gMessageBank;
        vt[1](self + 0x28c00, 0);
        char text2[64];
        char text[64];
        int id = -1;
        if (target_021a2b90[0x1041] != 0) {
            id = 0x700ab;
        } else if (IsTransferRecordSetEmpty(self) != 0) {
            id = 0x700ab;
        } else if (HasTransferRecordName_021efb78(self) != 0) {
            id = 0x700aa;
        } else if (HasMatchingTransferRecord(self) != 0) {
            id = 0x700ac;
            FormatTransferNumber(text, 0x40, ProcessLastTransferEntry(self), 2, 0, 0);
            SetMessageArg(self + 0x28cc8, 0, text);
        } else if (HasTransferRecordName_021efb34(self) != 0) {
            s32 first = 0;
            s32 second = 0;
            id = 0x700ad;
            ParseTransferDatesInRange(self, &first, &second);
            FormatTransferNumber(text, 0x40, first, 2, 0, 0);
            FormatTransferNumber(text2, 0x40, second, 2, 0, 0);
            SetMessageArg(self + 0x28cc8, 0, text);
            SetMessageArg(self + 0x28cc8, 1, text2);
        }
        if (id >= 0) {
            ExpandTextMarkers(self + 0x28cc8, GetMessageString(strings, id));
            DrawSceneText_02201974(self, *(void **)(self + 0x28ccc), 0x80, 0x3c, 0x10, 1);
        }
        int id2;
        if (I32(target_021a2b90, 0x1bc4) <= 0) {
            id2 = 0x700a6;
        } else {
            id2 = 0x700a5;
            FormatTransferNumber(text, 0x40, GetCappedSceneCounter(self), 2, 0, 1);
            SetMessageArg(self + 0x28cc8, 0, text);
        }
        if (id2 >= 0) {
            int x = 0x80;
            int w = 0x10;
            if (GetTransferEntryCappedCounter(self) != 0) {
                x = 0xbd;
                x += 2;
                w = 0x20;
            }
            ExpandTextMarkers(self + 0x28cc8, GetMessageString(strings, id2));
            DrawSceneText_02201974(self, *(void **)(self + 0x28ccc), x, 0x72, w, 1);
        }
        CopyTilesWithDefault(self + 0x28bd8, 0x16, 0x20);
    }
    ResetTransferRecordWidgetPair(self);
    if (show != 0) {
        s32 state = I32(self, 0x25f0);
        int sel = 0;
        if (state == 0) {
        } else if (state == 1) {
            sel = 1;
        }
        RefreshTransferPanelEntrySprites(self, ButtonAt(self, sel), target_02205238);
        SetTransferDialogTextForRecords(self);
    }
}
