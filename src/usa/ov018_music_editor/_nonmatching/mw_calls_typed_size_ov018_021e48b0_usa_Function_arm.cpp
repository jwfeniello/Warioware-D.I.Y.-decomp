/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyNoteEditorTool ov018_021e48b0_usa_Function
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define GetDisplayChild target_0201168c
#define LoadUpperScoreBackground target_021ea640
#define ApplyNoteEditorTool_data_021fcef8 target_021fcef8
#define ShowDefaultButtonHint target_02037cb4
#define InitTempoTiming target_020346e8
#define UpdatePlayheadSprites target_021eb160
#define HandleNoteEditorStopButton target_021e5240
#define SetSpriteAnimationIndex target_0200aa2c
#define gNoCallback target_020bfc00
#define gSound target_020ca010
#define gLid target_021a2b3c
#define gMusicEditOption target_021a2c40
#define gMusicEditTrack target_021a2c48
#define ApplyNoteEditorTool_data_02208198 target_02208198
#define gNoteEditorCallbacks target_02207820
#define SetDefaultBarTextFromButton target_02037c4c
#define PlaySoundEffect target_02005ba4
#define StartWidgetMotionPath target_02037d88
#define ConfigureScoreWindow target_021ea214
#define StopMicInputSampling target_020183dc
#define SetMasterVolume target_0200620c
#define ClearMotion target_0200d814
#define PositionScrollWidget_021e9894 target_021e9894
#define ToggleSoundSubPanel target_021e68f0
#define HideScoreControlsWhileBusy target_021eb444
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

struct Self;
extern "C" {
extern s16 ApplyNoteEditorTool_data_021fcef8[];
extern u8 target_021fb398[];
extern u32 gNoCallback[];
extern u8 gSound[];
extern u8 gLid[];
extern s32 gMusicEditOption;
extern s32 gMusicEditTrack;
extern u8 ApplyNoteEditorTool_data_02208198[];
extern u8 target_02207dc4[];
extern u8 gNoteEditorCallbacks[];
s32 GetDisplayChild(void *p, int idx);
void ShowDefaultButtonHint(Self *self, int v, int z);
void SetDefaultBarTextFromButton(Self *self, int v, int z);
void PlaySoundEffect(void *p, int v);
void SetEntryAnimation(void *p, int a, int b);
void StartWidgetMotionPath(void *p, s16 a, s16 b, s16 c, int d, int e);
void SetControlVisibility(void *p, int on);
void ConfigureScoreWindow(Self *self);
void InitTempoTiming(void *p, int v);
void StopMicInputSampling(void *p);
void SetMasterVolume(void *p, int a, int b);
void UpdatePlayheadSprites(Self *self);
void HandleNoteEditorStopButton(Self *self, void *p);
void SetSpriteAnimationIndex(void *p, s16 v);
void LoadUpperScoreBackground(Self *self);
void ClearMotion(void *p);
void PositionScrollWidget_021e9894(Self *self);
void ToggleSoundSubPanel(Self *self, void *p);
void HideScoreControlsWhileBusy(Self *self);
void ResetEditorIdleTimer(Self *self);
}

/* Bit 0 of a control's flags byte at +0x2c. The flN fields below are named
 * after their offset; each belongs to the control 0x2c bytes earlier. */
struct Flag {
    u8 on : 1;
    u8 rest : 7;
};
#pragma always_inline on
/* A pointer to member function, as stored by CodeWarrior: the function and
 * the adjustment to `this`. An array, because two named fields copy in a
 * different order than the retail code. */
struct Callback {
    int words[2];
};
struct Sub {
    u8 pad[0x2c];
    Flag fl;
};
struct Panel {
    u8 b[0x3b8];
};
/* A 368-byte control with a 2-bit priority field at +0x164. */
struct Widget {
    u8 pad[0x164];
    unsigned short low : 10, priority : 2, high : 4;
    u8 tail[10];
};
/* The music editor (0x2c000 bytes). */
struct Self {
    u8 pad0[0x44];
    int f44;
    u8 pad1[0x4c];
    Callback callback;  /* 0x94 */
    u8 pad2[0x257c];
    Flag fl2618;        /* list control at 0x25ec */
    u8 pad3[0xa9];
    s16 choice;         /* 0x26c2: entry chosen in the list at 0x25ec */
    s16 mode;           /* 0x26c4 */
    u8 pad4[0x60a];
    Flag fl2cd0;        /* list control at 0x2ca4 */
    u8 pad5[0xa9];
    s16 choice2;        /* 0x2d7a: entry chosen in the list at 0x2ca4 */
    u8 pad6[0x56c];
    Flag fl32e8;
    u8 pad7[0x16f];
    Flag fl3458;
    u8 pad8[0x16f];
    Flag fl35c8;
    u8 pad9[0x16f];
    Flag fl3738;
    u8 pad10[0x16f];
    Flag fl38a8;
    u8 pad11[0x16f];
    Flag fl3a18;
    u8 pad12[0x16f];
    Flag fl3b88;
    u8 pad13[0x16f];
    Flag fl3cf8;
    u8 pad14[0x16f];
    Flag fl3e68;
    u8 pad15[0x16f];
    Flag fl3fd8;
    u8 pad16[0x16f];
    Flag fl4148;
    u8 pad17[0x16f];
    Flag fl42b8;
    u8 pad18[0x38f];
    u8 *table;          /* 0x4648 */
    u8 pad19[0x520];
    Sub sub;            /* 0x4b6c */
    u8 pad20[0x64f3];
    Widget widgets[0x7f]; /* 0xb08c: the score's note sprites */
    u8 pad21[0x19c];
    Flag fl168b8;
    u8 pad22[0x3b03];
    Panel panels[3];    /* 0x1a3bc */
    u8 pad23[0x1085c];
    int f2b740;
    int editMode;       /* 0x2b744 */
    s16 lastChoice;     /* 0x2b748: set to `choice` */
    u8 padend[0x8b6];
};

#define A(off) ((u8 *)self + (off))

/* Applies the entry chosen in the list at 0x25ec (or, for entry 2, in the
 * list at 0x2ca4): shows its prompt (or loads a resource when editMode is 2),
 * plays sound 5, animates the widget at 0x2207c, sets the flag bits of a
 * row of controls, resets the callback at 0x94 and the widgets' priority.
 * If `mode` is 3 it also resets tempo timing and master volume. Entries 2
 * and 3 then set up their own controls; any other entry is stored in
 * lastChoice. */
extern "C" void ApplyNoteEditorTool(Self *self)
{
    s32 entry;
    s16 choice;
    int i;

    entry = GetDisplayChild(A(0x25ec), self->choice);
    if (self->choice == 2)
        entry = GetDisplayChild(A(0x2ca4), self->choice2);
    if (self->editMode != 2) {
        ShowDefaultButtonHint(self, entry, 0);
        self->editMode = 0;
    } else {
        SetDefaultBarTextFromButton(self, entry, 0);
    }
    PlaySoundEffect(A(0x2347c), 5);
    SetEntryAnimation(A(0x342c), 0, 0);
    {
    StartWidgetMotionPath(A(0x2207c), ((s16 *)(target_021fb398 + self->choice * 64))[4],
                                ((s16 *)(target_021fb398 + self->choice * 64))[1],
                                (s16)(((s16 *)(target_021fb398 + self->choice * 64))[2] + 0xc0),
                                ApplyNoteEditorTool_data_021fcef8[1], ApplyNoteEditorTool_data_021fcef8[2]);
    }
    self->fl3fd8.on = 0;
    self->fl4148.on = 0;
    self->fl42b8.on = 0;
    self->fl3a18.on = 1;
    self->fl3cf8.on = 1;
    self->fl3e68.on = 1;
    self->fl168b8.on = 1;
    SetControlVisibility(self->panels[0].b, 0);
    SetControlVisibility(self->panels[1].b, 0);
    SetControlVisibility(self->panels[2].b, 0);

    self->callback = *(Callback *)gNoCallback;
    Sub *f = &self->sub;
    if (f->fl.on) {
        self->fl35c8.on = 1;
        self->fl3738.on = 1;
        self->fl38a8.on = 1;
    }
    for (i = 0; i < 0x7f; i++)
        { Widget *w = &self->widgets[i]; w->priority = 0; }
    ConfigureScoreWindow(self);

    if (self->mode == 3) {
        InitTempoTiming(A(0x2be4c), 0);
        StopMicInputSampling(A(0x2bf78));
        SetMasterVolume(gSound, 0x7f, 1);
        gLid[5] &= ~0x20;
        SetEntryAnimation(A(0x64f4), 0, gMusicEditOption == 1 ? 3 : 0);
        UpdatePlayheadSprites(self);
        if ((u32)(self->f2b740 - 1) <= 1)
            HandleNoteEditorStopButton(self, A(0x44d4));
        SetSpriteAnimationIndex(A(0x470c), 0xdd);
        self->table = ApplyNoteEditorTool_data_02208198;
        LoadUpperScoreBackground(self);
    }

    choice = self->choice;
    switch (choice) {
    case 2:
        GetDisplayChild(A(0x2ca4), self->choice2);
        self->fl2618.on = 0;
        self->fl2cd0.on = 1;
        self->fl32e8.on = 0;
        self->fl3458.on = 1;
        self->fl3a18.on = 0;
        self->fl35c8.on = 0;
        self->fl3738.on = 0;
        self->fl38a8.on = 0;
        self->fl3b88.on = 0;
        self->fl3cf8.on = 1;
        LoadUpperScoreBackground(self);
        break;
    case 3:
        InitTempoTiming(A(0x2be4c), -20);
        ClearMotion(A(0x6518));
        SetEntryAnimation(A(0x64f4), 0, 6);
        UpdatePlayheadSprites(self);
        if ((u32)(self->f2b740 - 1) <= 1)
            HandleNoteEditorStopButton(self, A(0x44d4));
        ShowDefaultButtonHint(self, entry, 0);
        self->table = target_02207dc4;
        SetEntryAnimation(A(0x4644), 2, 0);
        SetControlVisibility(self->panels[0].b, 0);
        LoadUpperScoreBackground(self);
        self->f44 = 0;
        {
        Callback cb = *(Callback *)(gNoteEditorCallbacks + 0x398);
        cb.words[1] -= 0x70;
        self->callback = cb;
        }
        self->fl2618.on = 0;
        SetControlVisibility(A(0x2b30), 0);
        self->fl32e8.on = 0;
        self->fl3458.on = 1;
        self->fl35c8.on = 0;
        self->fl3738.on = 0;
        self->fl38a8.on = 0;
        self->fl3a18.on = 0;
        self->fl3cf8.on = 0;
        self->fl3b88.on = 0;
        PositionScrollWidget_021e9894(self);
        self->fl168b8.on = 0;
        if (!f->fl.on)
            ToggleSoundSubPanel(self, A(0x4fbc));
        SetSpriteAnimationIndex(A(0x51f4), (s16)(gMusicEditTrack * 3 + 0x116));
        for (i = 0; i < 0x7f; i++)
            { Widget *w = &self->widgets[i]; w->priority = 1; }
        break;
    default:
        self->lastChoice = choice;
    }
    HideScoreControlsWhileBusy(self);
    ResetEditorIdleTimer(self);
}
