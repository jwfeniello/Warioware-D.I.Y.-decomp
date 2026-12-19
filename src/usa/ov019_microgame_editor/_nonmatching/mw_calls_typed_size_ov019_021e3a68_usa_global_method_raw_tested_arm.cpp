/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenEditorObjectOrder ov019_021e3a68_usa_global_method_raw
#define SetControlVisibility target_0200ea20
#define SetMotionReverse target_0200ee2c
#define gMicrogameEditorCallbacks target_0220b5e0
#define PlaceDisplayObject target_0200ef44
#define CountActiveMicrogameObjects target_020313b4
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define IsObjectRuleSlotUsed target_02030a34
#define GetObjectName target_02030f94
#define GetObjectInOrder target_02031618
#define gSaveWriteRecord target_021cb850
#define InitCanvasSurface target_01ff82f0
#define RestartMicrogameRuntime target_01ff9d5c
#define PlaceDisplayObjectAt target_0200ef78
#define MoveDisplayObjectTo target_0200f084
#define PositionObjectSpriteOverlays target_02033068
#define ShowButtonStateAndPlaySound target_02037bd4
#define ShowPassingButtonHint target_02037d3c
#define ResetEditorIdleTimer target_02039d3c
#define PositionObjectSelectionCursor target_021e9ab0
#define DrawObjectLabelText target_021f17e0
#define ShowObjectInfoPanel target_02203568
#define PositionEditorPanel_02204278 target_02204278
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern "C" s32 IsObjectRuleSlotUsed(...);
extern "C" s32 GetObjectName(...);
extern "C" s32 CountActiveMicrogameObjects(...);
extern "C" s8 GetObjectInOrder(...);
extern "C" u8 gScreens[];
extern "C" u8 gSaveWriteRecord[];
extern "C" u8 gMicrogameEditorCallbacks[];
extern "C" void InitCanvasSurface(...);
extern "C" void RestartMicrogameRuntime(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void SetControlVisibility(...);
extern "C" void SetMotionReverse(...);
extern "C" void PlaceDisplayObject(...);
extern "C" void PlaceDisplayObjectAt(...);
extern "C" void MoveDisplayObjectTo(...);
extern "C" void PositionObjectSpriteOverlays(...);
extern "C" void ShowButtonStateAndPlaySound(...);
extern "C" void ShowPassingButtonHint(...);
extern "C" void ResetEditorIdleTimer(...);
extern "C" void PositionObjectSelectionCursor(...);
extern "C" void DrawObjectLabelText(...);
extern "C" void ShowObjectInfoPanel(...);
extern "C" void PositionEditorPanel_02204278(...);

struct Object_021a0ad0 {
    void method_02008e20(s32);
};
extern "C" Object_021a0ad0 gBgLayers;
struct Object_021a0b0c {
    void method_02008e20(s32);
};
extern "C" Object_021a0b0c target_021a0b0c;
#define LIST (*(u32 **)gSaveWriteRecord)
/* Press handler of the toolbar's layer order button: sends the object view's
 * buttons away, stops the preview, copies the objects' drawing order for
 * editing and lays the objects' cards out along a diagonal, front to back,
 * with the first one selected. */
extern "C" void OpenEditorObjectOrder(u8 *a0, u8 *a1)
{
  int i;
  int n;
  int sel;
  int half;

  ShowButtonStateAndPlaySound(a0, a1, 0, 1, 0);
  a0[0x58] |= 0x80;
  SetControlVisibility(a0 + 0x21678, 0);
  MoveDisplayObjectTo(a0 + 0x21678, 0, 0, 8, 4);
  *(u32 *)(a0 + 0x2172c) = *(u32 *)(gMicrogameEditorCallbacks + 0xd8);
  *(s32 *)(a0 + 0x21730) = *(s32 *)(gMicrogameEditorCallbacks + 0xdc) - 0x70;
  SetControlVisibility(a0 + 0x22f28, 0);
  ShowPassingButtonHint(a0, a1, 0);
  SetMotionReverse(a0 + 0x2ac8, 0);
  SetMotionReverse(a0 + 0x2c38, 0);
  SetMotionReverse(a0 + 0x3088, 0);
  SetMotionReverse(a0 + 0x5308, 1);
  SetMotionReverse(a0 + 0x5478, 1);
  SetMotionReverse(a0 + 0x4bd8, 0);
  SetMotionReverse(a0 + 0x4d48, 0);
  SetMotionReverse(a0 + 0x4eb8, 0);
  SetMotionReverse(a0 + 0x55e8, 0);
  SetMotionReverse(a0 + 0x63b0, 0);
  SetControlVisibility(a0 + 0x5028, 0);
  SetControlVisibility(a0 + 0x5198, 0);
  SetControlVisibility(a0 + 0x7bc8, 0);
  SetControlVisibility(a0 + 0xa9f8, 0);
  (*(u32 *)(gScreens + 0x64)) = 2;
  (*(u32 *)(gScreens + 0x70)) = 3;
  gBgLayers.method_02008e20((s32)(0));
  target_021a0b0c.method_02008e20((s32)(0));
  RestartMicrogameRuntime(a0 + 0x2b99c);
  {
    u8 *b = a0 + 0x5db98;
    for (i = 0; i < 0xf; i++) {
      PositionObjectSpriteOverlays(b + i * 0x118);
    }
  }
  SetControlVisibility(a0 + 0x6d28, 0);
  {
    u8 *p0 = a0 + 0x21828;
    u8 *p1 = a0 + 0x24870;
    u8 *p2 = a0 + 0x232e0;
    u8 *p3 = a0 + 0x25e00;
    for (i = 0; i < 0xf; i++) {
      int o = i * 0x170;
      SetControlVisibility(p0 + o, 0);
      SetControlVisibility(p1 + o, 0);
      SetControlVisibility(p2 + o, 0);
      SetControlVisibility(p3 + o, 0);
    }
  }
  for (i = 0; i < 0xf; i++) {
    a0[i + 0x2b74d] = 0;
  }
  for (i = 0; i < CountActiveMicrogameObjects(LIST); i++) {
    a0[i + 0x2b74d] = GetObjectInOrder(LIST, i);
  }
  *(s32 *)(a0 + 0x2b768) = -1;
  n = CountActiveMicrogameObjects(LIST);
  if (*(s32 *)(a0 + 0x2b768) == -1 ||
      IsObjectRuleSlotUsed(LIST, *(s32 *)(a0 + 0x2b768), 0) == 0) {
    *(s32 *)(a0 + 0x2b768) = (s8)a0[0x2b74d];
    *(s32 *)(a0 + 0x2b814) = (s8)a0[0x2b74d];
    ShowObjectInfoPanel(a0);
    PositionEditorPanel_02204278(a0, *(s32 *)(gMicrogameEditorCallbacks + 0x420),
                    *(s32 *)(gMicrogameEditorCallbacks + 0x424) - 0x70);
  }
  for (i = 0; i < 0xf; i++) {
    a0[i * 0x170 + 0x21840] = 0xf;
  }
  for (i = 0; i < n; i++) {
    a0[(s8)a0[i + 0x2b74d] * 0x170 + 0x21840] = i;
  }
  for (sel = 0; sel < n; sel++) {
    if (*(s32 *)(a0 + 0x2b768) == (s8)a0[sel + 0x2b74d]) {
      break;
    }
  }
  half = (0xf - n) / 2;
  {
    u8 *base = a0 + 0x21828;
    for (i = 0; i < n; i++) {
      u8 *w = base + (s8)a0[i + 0x2b74d] * 0x170;
      u16 *fl;
      int k;
      SetControlVisibility(w, 1);
      w[0xde] = i + 1;
      fl = (u16 *)(w + 0x164);
      k = i + half;
      if (i == sel) {
        *fl &= 0xfff;
      } else {
        *fl = (*fl & 0xfff) | 0x2000;
      }
      PlaceDisplayObject(w, (s16)(k * 0xb + 0x36), (s16)(0x87 - k * 5));
    }
  }
  {
    u8 *p1 = a0 + 0x24870;
    u8 *p2 = a0 + 0x232e0;
    u8 *p3 = a0 + 0x25e00;
    u8 *p4 = a0 + 0x25f0;
    for (i = 0; i < n; i++) {
      s8 id = a0[i + 0x2b74d];
      int o = id * 0x170;
      u8 *qa = p1 + o;
      u8 *qb = p2 + o;
      u8 *qc = p3 + o;
      u8 c;
      int d;
      s16 x, y;
      SetControlVisibility(qa, 1);
      SetControlVisibility(qb, 1);
      SetControlVisibility(qc, 1);
      if (i == sel) {
        SetSpriteAnimationIndex(qa + 200, 0xdb);
      } else {
        SetSpriteAnimationIndex(qa + 200, 0xda);
      }
      c = i + 1;
      qa[0xde] = c;
      qb[0xde] = c;
      qc[0xde] = c;
      d = i - sel;
      x = d + 0x5d;
      y = 0x4a - (d + 1) * 0xe;
      PlaceDisplayObject(qa, x, y);
      PlaceDisplayObject(qb, x, y);
      PlaceDisplayObject(qc, (s16)(x - 0x2e), y);
      InitCanvasSurface(p4 + id * 0x28, 8, 2);
      DrawObjectLabelText(a0, id, qc, GetObjectName(LIST, id), 0xe);
    }
  }
  a0[0x22e96] = sel + 1;
  PositionObjectSelectionCursor(a0);
  PlaceDisplayObjectAt(a0 + 0x22db8, a0 + *(s32 *)(a0 + 0x2b768) * 0x170 + 0x21828);
  ResetEditorIdleTimer(a0);
}
