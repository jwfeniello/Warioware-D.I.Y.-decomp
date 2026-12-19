/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressEditorSetupBack ov019_021e74ec_usa_Function
#define SetMotionReverse target_0200ee2c
#define gNoCallback target_020bfc00
#define PositionEditorPanel_0220421c target_0220421c
#define WriteRuleBits target_0202d610
#define GetEditorModePanel target_022059e8
#define gMicrogameEditorCallbacks target_0220b5e0
#define SlideEditorControl_02203174 target_02203174
#define ClearEditorControlsDirtyFlag target_022036c0
#define ReadRuleBits target_0202d690
#define ClampRuleValue target_021e389c
#define gSaveWriteRecord target_021cb850
#define ShowButtonStateAndPlaySound target_02037bd4
#define RemoveEditorDrawnArea target_02201864
#define RefreshEditorObjectToolbar target_021fd5b0
#define StartMotionDelay target_0200f274
#define SetEditorBlendMode2 target_02204444
#define SlideEditorControl_022030bc target_022030bc
#define ReturnMessageBar target_02039864
#define PlaySoundEffect target_02005ba4
#define StopSoundPlayer target_02005be0
#define CountRuleConditions target_0202dde8
#define CountRuleActions target_0202de40
#define GetEditorToolbarOffset target_02203634
#define MoveDisplayObjectTo target_0200f084
#define PlayMotionWithCallback target_0200ee5c
#define PositionSelectedObjectSlotMarker target_021efec4
#define InvalidateEditorListItems target_021fc764
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct MemberFn {
    u32 a;
    u32 b;
};

extern "C" {
extern MemberFn gNoCallback;
extern u8 gMicrogameEditorCallbacks[];
extern u8 *gSaveWriteRecord;
void ShowButtonStateAndPlaySound(u8 *o, u32 a1, int a2, int a3, int a4);
void RemoveEditorDrawnArea(u8 *o);
void RefreshEditorObjectToolbar(u8 *o, int a, int b, int c);
void SetMotionReverse(u8 *p, int v);
void StartMotionDelay(u8 *p, int v);
void SetEditorBlendMode2(u8 *o);
u32 GetEditorModePanel(u8 *o);
void SlideEditorControl_02203174(u8 *o, u32 p, int v);
void SlideEditorControl_022030bc(u8 *o, u32 p, int v);
void ReturnMessageBar(u8 *o);
void PlaySoundEffect(u8 *p, int v);
void StopSoundPlayer(u8 *p, int v);
void WriteRuleBits(u8 *p, int a, int b, int c);
int CountRuleConditions(u8 *p);
int CountRuleActions(u8 *p);
void ClearEditorControlsDirtyFlag(u8 *o);
void PositionEditorPanel_0220421c(u8 *o, MemberFn fn);
u32 ReadRuleBits(u8 *p, int a, int b);
int ClampRuleValue(u32 v, int a, int b);
int GetEditorToolbarOffset(u8 *o);
void MoveDisplayObjectTo(u8 *p, int a, int b, int c, int d);
void PlayMotionWithCallback(u8 *p, int a, MemberFn fn);
void PositionSelectedObjectSlotMarker(u8 *o);
void InvalidateEditorListItems(u8 *o);
void ResetEditorIdleTimer(u8 *o);
}

#define B(off) (*(u8 *)(o + (off)))
#define W(off) (*(s32 *)(o + (off)))
#define STATE W(0x2b730)
#define CLEAR_BIT0(off) (B(off) &= ~1)
#define SLOT_ENTRY(base) (gSaveWriteRecord + 0xbb89 + W(0x2b768) * 0x2d0 + W(0x2b76c) * 0x78)

/* Press handler of Back and Cancel. On an area question it only removes the
 * area drawn. Otherwise it slides the open panel away, drops a condition or
 * action that was begun and not finished, and hides the buttons of the
 * question; StepBackEditorRuleWizard then opens the one before. */
extern "C" void PressEditorSetupBack(u8 *o, u32 a1)
{
    ShowButtonStateAndPlaySound(o, a1, 0, 1, 0);

    s32 st = STATE;
    switch (st) {
    case 9:
    case 0x16:
    case 0x2d:
    case 0x33:
        if (B(0x2b82c) != 0) {
            RemoveEditorDrawnArea(o);
            return;
        }
        break;
    }

    switch (st) {
    case 0: {
        W(0x2b814) = -1;
        RefreshEditorObjectToolbar(o, 0, 0, 0);
        SetMotionReverse(o + 0x3d78, 1);
        B(0x58) |= 0x80;
        StartMotionDelay(o + 0x38, 8);
        s32 x = *(s32 *)(gMicrogameEditorCallbacks + 0x758);
        s32 y = *(s32 *)(gMicrogameEditorCallbacks + 0x75c) - 0x70;
        W(0xec) = x;
        W(0xf0) = y;
        break;
    }
    case 0xd:
    case 0x41: {
        B(0x58) |= 0x80;
        SetEditorBlendMode2(o);
        u32 p = GetEditorModePanel(o);
        if (p != 0)
            SlideEditorControl_02203174(o, p, 0);
        SetMotionReverse(o + 0x4618, 0);
        SetMotionReverse(o + 0x4788, 0);
        SetMotionReverse(o + 0x48f8, 0);
        SetMotionReverse(o + 0x4a68, 0);
        ReturnMessageBar(o);
        break;
    }
    case 0x1c:
    case 0x3f:
    case 0x44: {
        B(0x58) |= 0x80;
        u32 p = GetEditorModePanel(o);
        if (p != 0)
            SlideEditorControl_02203174(o, p, 1);
        break;
    }
    default: {
        B(0x58) |= 0x80;
        u32 p = GetEditorModePanel(o);
        if (p != 0)
            SlideEditorControl_022030bc(o, p, 1);
        break;
    }
    }

    if (STATE == 0)
        PlaySoundEffect(o + 0x29d8, 6);
    StopSoundPlayer(o + 0x29e0, 0);

    st = STATE;
    u8 *rows = o + 0x2b7a0;
    s32 row = W(0x2b7ec) * 12;
    s32 col = W(0x2b7e8);
    switch (st) {
    case 5:
        WriteRuleBits(rows + row, 0, 4, 0);
        W(0x2b7ec)--;
        break;
    case 0xe:
        WriteRuleBits(o + 0x2b770 + col * 8, 0, 4, 0);
        W(0x2b7e8)--;
        break;
    case 0x1e:
        WriteRuleBits(rows + row, 0, 4, 0);
        W(0x2b7ec)--;
        break;
    case 0x42:
        WriteRuleBits(o + 0x2b848 + col, 0, 4, 0);
        W(0x2b7e8)--;
        break;
    }

    s32 limitA = CountRuleConditions(SLOT_ENTRY());
    s32 limitB = CountRuleActions(SLOT_ENTRY());

    st = STATE;
    if (st == 3 || st == 0xd) {
        ClearEditorControlsDirtyFlag(o);
        SetMotionReverse(o + 0x37b8, 0);
    } else if (st == 0xe) {
        u8 f0 = B(0x2b7f0);
        if ((f0 == 0 && B(0x2b7f1) == 0) || W(0x2b7e8) < limitA) {
            if (f0 != 0 || W(0x2b76c) == 0) {
                ClearEditorControlsDirtyFlag(o);
                SetMotionReverse(o + 0x37b8, 0);
            }
        }
    }

    switch (STATE) {
    case 3:
        PositionEditorPanel_0220421c(o, gNoCallback);
        CLEAR_BIT0(0xf0bc);
        break;
    case 14:
        PositionEditorPanel_0220421c(o, gNoCallback);
        if ((B(0x2b7f0) == 0 && B(0x2b7f1) == 0) || W(0x2b7e8) < limitA)
            CLEAR_BIT0(0xf0bc);
        break;
    case 30: {
        PositionEditorPanel_0220421c(o, gNoCallback);
        u8 f0 = B(0x2b7f0);
        if ((f0 == 0 && B(0x2b7f1) == 0) || W(0x2b7ec) < limitB) {
            if (f0 == 0)
                CLEAR_BIT0(0xf0bc);
        }
        break;
    }
    case 5: case 15: case 16: case 18: case 23: case 25: case 27: case 31:
    case 56: case 57: case 60: case 62:
        PositionEditorPanel_0220421c(o, gNoCallback);
        CLEAR_BIT0(0xef4c);
        break;
    case 32: case 41: case 48: case 49: case 53:
        PositionEditorPanel_0220421c(o, gNoCallback);
        CLEAR_BIT0(0xeddc);
        break;
    case 6: case 7: case 8: case 9: case 11: case 17: case 19: case 20: case 21:
    case 22: case 24: case 26: case 33: case 34: case 35: case 36: case 37: case 38:
    case 39: case 40: case 42: case 43: case 44: case 45: case 47: case 50: case 51:
    case 52: case 54: case 55: case 58: case 67:
        PositionEditorPanel_0220421c(o, gNoCallback);
        break;
    case 4: case 59: case 63: {
        PositionEditorPanel_0220421c(o, gNoCallback);
        int r = ClampRuleValue(ReadRuleBits(rows + row, 0, 4), 0, 7);
        if (r == 1) {
            if (ClampRuleValue(ReadRuleBits(rows + row, 4, 4), 0, 5) == 1)
                CLEAR_BIT0(0xeddc);
        } else if (r == 3) {
            CLEAR_BIT0(0xef4c);
        }
        break;
    }
    }

    switch (STATE) {
    case 0xc:
    case 0x1c:
    case 0x3f:
    case 0x44:
        SetMotionReverse(o + 0x4058, 0);
        SetMotionReverse(o + 0x4338, 0);
        SetMotionReverse(o + 0x44a8, 0);
        break;
    }

    switch (STATE) {
    case 0xa: case 0x15: case 0x17: case 0x23: case 0x2e: case 0x30: case 0x35: case 0x42:
        MoveDisplayObjectTo(o + 0xd8d0, 0x100, GetEditorToolbarOffset(o), 8, 4);
        PlayMotionWithCallback(o + 0xd8d0, 0, gNoCallback);
        break;
    case 0xd:
        PositionSelectedObjectSlotMarker(o);
        break;
    }

    switch (STATE) {
    case 0xc: case 0xd: case 0x1c: case 0x3f: case 0x41: case 0x44:
        InvalidateEditorListItems(o);
        break;
    }

    SetMotionReverse(o + 0xc84, 0);
    ResetEditorIdleTimer(o);
}
