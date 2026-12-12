/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorObjectListEntry ov019_021e855c_usa_SelectEditorObjectListEntry
#define IsEditorModeAvailable target_02206698
#define SetEditorControlByIndex target_02206510
#define MoveSpriteToObjectPos target_0200f144
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define HideEditorPanelWithMotion target_02039864
#define ShowEditorCursorWidget target_02203568
#define PositionEditorPanel_02204278 target_02204278
#define RefreshEditorObjectToolbar target_021fd5b0
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
struct Flags {
  u8 low : 3, focus : 1, high : 4;
};
extern "C" {
extern Action target_0220b5e0[];
int IsEditorModeAvailable(u8 *), SetEditorControlByIndex(u8 *, int, int, int);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), SetControlVisibility(u8 *, int),
    MoveControlToControl(u8 *, u8 *), HideEditorPanelWithMotion(u8 *), ShowEditorCursorWidget(u8 *),
    PositionEditorPanel_02204278(u8 *, Binding), RefreshEditorObjectToolbar(u8 *, int, int, int),
    PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}

extern "C" void SelectEditorObjectListEntry(u8 *s,
                                                               u8 *widget) {
  if (*(int *)(s + 0x2b814) == widget[188] - 1)
    return;
  int mode = *(int *)(s + 0x2b730);
  if (mode) {
    if (mode == 66) {
      if (IsEditorModeAvailable(s))
        return;
    } else if (SetEditorControlByIndex(s, *(int *)(s + 0x2b768), *(int *)(s + 0x2b76c),
                               *(int *)(s + 0x2b808)))
      return;
  }
  *(int *)(s + 0x2b814) = widget[188] - 1;
  if (((Flags *)(s + 0xc1f0))->focus)
    MoveSpriteToObjectPos(s + 0xc1d0, widget, 8, 4);
  else {
    SetControlVisibility(s + 0xc1d0, 1);
    MoveControlToControl(s + 0xc1d0, widget);
  }
  HideEditorPanelWithMotion(s);
  ShowEditorCursorWidget(s);
  if (!*(int *)(s + 0x2b730)) {
    *(int *)(s + 0x2b768) = *(int *)(s + 0x2b814);
    PositionEditorPanel_02204278(s, static_cast<Binding>(target_0220b5e0[219]));
    RefreshEditorObjectToolbar(s, 0, 0, 1);
  }
  PlaySoundEffect(s + 0x29d8, 14);
  ResetEditorIdleTimer(s);
}
