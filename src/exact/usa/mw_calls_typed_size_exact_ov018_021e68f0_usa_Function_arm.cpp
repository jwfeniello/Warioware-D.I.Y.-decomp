/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleSoundSubPanel ov018_021e68f0_usa_Function
#define StartWidgetMotionDefault target_0200d75c
#define PlaySoundEffect target_02005ba4
#define UpdateAnimationTimer target_0200d814
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define AnimatePromptText target_0203956c
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateTrackSelectorSprite target_021eadfc
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

extern "C" {
extern u8 gMessageBank[];
extern s32 gMusicEditTrack;
extern u8 target_02207820[];
s32 GetMessageString(void *p, int id);
void AnimatePromptText(void *self, int v, int z);
void PlaySoundEffect(void *p, int v);
void ActivateButtonAndPlaySound(void *self, int a, int b, int c, int d);
void UpdateAnimationTimer(void *p);
void StartWidgetMotionDefault(void *p, int a, int b, int c, int d, int e);
void UpdateTrackSelectorSprite(void *self);
void SetEntryAnimation(void *p, int a, int b);
void SetSpriteAnimationIndex(void *p, s16 v);
void SetControlVisibility(void *p, int on);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 3; };
struct Vec { u32 x, y; };
#define SETBIT0(p, m) (FLD(p, 0x2c, u8) = (FLD(p, 0x2c, u8) & ~1) | (m))
#define SAY(id) AnimatePromptText(self, GetMessageString(gMessageBank, (id)), 0)

/* Toggles bit 0 of byte 0x2C of three panel widgets (0x4B6C, 0x4CDC, 0x4E4C)
 * and, unless editor field 0x26C2 is 2 or 3, of three more (0x359C, 0x370C,
 * 0x387C). Refused with a prompt (messages 0x130055/0x130056) and sound 3
 * when the bit is set and field 0x26C2 is 3, or when pressed by a button while
 * field 0x2B774 is 1 and the rhythm track is being edited. When the bit was
 * set, the three panel widgets are animated by 0x46 - 13 * field 0x2B774.
 * `button` is 0 when not called from a button press. */
extern "C" void ToggleSoundSubPanel(u8 *self, int button)
{
    u8 *a = self + 0x4b6c;
    u8 *b = self + 0x4e4c;
    u8 *c = self + 0x4cdc;
    u8 *p, *q, *r;
    int newBit;
    u32 m;
    s16 h;
    s16 kind;

    newBit = !FLD(a, 0x2c, Bits).b0;
    if (FLD(self, 0x4fdd, Bits).b4)
        return;
    if (!newBit && FLD(self, 0x26c2, s16) == 3) {
        SAY(0x130055);
        PlaySoundEffect(self + 0x2347c, 3);
        return;
    }
    if (button != 0 && FLD(self, 0x2b774, s32) == 1 && gMusicEditTrack == 4) {
        SAY(0x130056);
        PlaySoundEffect(self + 0x2347c, 3);
        return;
    }
    if (button != 0)
        ActivateButtonAndPlaySound(self, button, 0, 1, 0);
    if (newBit) {
        if (button != 0) {
            SAY(0x130000);
            PlaySoundEffect(self + 0x2347c, 8);
        }
    } else {
        h = (s16)(0x46 - FLD(self, 0x2b774, s32) * 13);
        UpdateAnimationTimer(a + 0x24);
        UpdateAnimationTimer(b + 0x24);
        UpdateAnimationTimer(c + 0x24);
        StartWidgetMotionDefault(a + 0x24, 0, -1, 0, 0, 4);
        StartWidgetMotionDefault(a + 0x24, 8, -1, 0, h, 0);
        StartWidgetMotionDefault(b + 0x24, 0, -1, 0, 0, 4);
        StartWidgetMotionDefault(b + 0x24, 8, -1, 0, h, 0);
        StartWidgetMotionDefault(c + 0x24, 0, -1, 0, 0, 4);
        StartWidgetMotionDefault(c + 0x24, 8, -1, 0, h, 0);
        UpdateTrackSelectorSprite(self);
        if (button != 0)
            SAY(0x130059);
        SetEntryAnimation(self + 0x4cdc, 0, 0);
    }
    SetSpriteAnimationIndex(self + 0x5084, 0x10a);
    SetSpriteAnimationIndex(self + 0x51f4, (s16)(gMusicEditTrack * 3 + 0x115));
    SetControlVisibility(self + 0x4cdc, 1);

    m = newBit & 1;
    FLD(a, 0x20, u8) |= 0x80;
    SETBIT0(a, m);
    SETBIT0(b, m);
    SETBIT0(c, m);
    {
        Vec v = FLD(target_02207820, 0xf8, Vec);
        v.y -= 0x70;
        FLD(a, 0x5c, u32) = v.x;
        FLD(a, 0x60, u32) = v.y;
    }
    p = self + 0x359c;
    q = self + 0x370c;
    r = self + 0x387c;
    FLD(p, 0x20, u8) |= 0x80;
    FLD(q, 0x20, u8) |= 0x80;
    FLD(r, 0x20, u8) |= 0x80;
    kind = FLD(self, 0x26c2, s16);
    if (kind != 2 && kind != 3) {
        SETBIT0(p, m);
        SETBIT0(q, m);
        SETBIT0(r, m);
    }
}
