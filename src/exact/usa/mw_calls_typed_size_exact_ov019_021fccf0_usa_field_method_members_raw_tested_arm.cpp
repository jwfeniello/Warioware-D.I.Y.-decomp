/* WarioWare D.I.Y., ARM946E-S. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorSlotButtons ov019_021fccf0_usa_field_method_members_raw
#define SetAnimationActive target_0200ee2c
#define IsEditorRuleSet target_02030ad8
#define IsEditorModeAvailable target_02206698
#define IsEditorFeatureUnlocked target_022063dc
#define SetEntryAnimation target_02011960
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef int s32;
typedef unsigned char u8;

extern "C" s32 IsEditorRuleSet(s32, s32);
extern "C" s32 IsEditorFeatureUnlocked(void *);
extern "C" s32 IsEditorModeAvailable(void *);
extern "C" s32 target_021cb850;
extern "C" void SetAnimationActive(void *, s32);
extern "C" void MoveControlToControl(void *, void *);
extern "C" void SetEntryAnimation(void *, s32, s32);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};

struct Widget_21fccf0 {
    u8 data[0x170];
};

struct Scene_21fccf0 {
    u8 pad_0[0x2dd4];
    u8 active : 1;
    u8 pad_2dd5[0x2f18 - 0x2dd5];
    Widget_21fccf0 widgets[20];
    u8 pad_4bd8[0x148b8 - 0x4bd8];
    Widget_21fccf0 entries[6];
    Object_0200ea20 member_15158;
    u8 pad_15159[0x2b76c - 0x15159];
    s32 selected;
};

extern "C" void RefreshEditorSlotButtons(Scene_21fccf0 *self)
{
    s32 ctx;
    s32 notFound;
    s32 found;
    s32 left;
    s32 right;
    s32 last;
    s32 i;

    self->active = 1;
    s32 &g = target_021cb850;
    ctx = g;
    notFound = IsEditorRuleSet(ctx, self->selected) == 0;
    found = notFound == 0;
    SetAnimationActive(&self->widgets[0], found);
    SetAnimationActive(&self->widgets[3], found && IsEditorModeAvailable(self) == 0);
    SetAnimationActive(&self->widgets[4], 0);
    SetAnimationActive(&self->widgets[5], notFound && IsEditorModeAvailable(self) == 0);
    SetAnimationActive(&self->widgets[6], 0);
    SetAnimationActive(&self->widgets[16], found && IsEditorModeAvailable(self) == 0);

    left = 0;
    if (self->selected >= 1 && (IsEditorRuleSet(ctx, self->selected) != 0 || IsEditorRuleSet(ctx, self->selected - 1) != 0)) {
        left = 1;
    }
    right = 0;
    if (self->selected <= 4 && (IsEditorRuleSet(ctx, self->selected) != 0 || IsEditorRuleSet(ctx, self->selected + 1) != 0)) {
        right = 1;
    }
    last = 0;
    if (self->selected <= 4 && IsEditorRuleSet(ctx, self->selected) != 0 && IsEditorRuleSet(ctx, self->selected + 1) == 0) {
        last = 1;
    }
    SetAnimationActive(&self->widgets[17], IsEditorFeatureUnlocked(self) == 0 && left);
    SetAnimationActive(&self->widgets[18], IsEditorFeatureUnlocked(self) == 0 && right);
    SetAnimationActive(&self->widgets[19], IsEditorFeatureUnlocked(self) == 0 && last);
    SetEntryAnimation(&self->widgets[16], 0, 0);

    if (IsEditorModeAvailable(self) != 0) {
        SetAnimationActive(&self->widgets[0], 0);
        if (IsEditorRuleSet(g, self->selected) == 0) {
            self->member_15158.method_0200ea20(0);
            for (i = 0; i < 6; i++) {
                if (IsEditorRuleSet(g, i) != 0) {
                    self->selected = i;
                    SetAnimationActive(&self->widgets[4], 1);
                    self->member_15158.method_0200ea20(1);
                    MoveControlToControl(&self->member_15158, &self->entries[self->selected]);
                    SetAnimationActive(&self->widgets[0], 1);
                    break;
                }
            }
        } else {
            SetAnimationActive(&self->widgets[4], 1);
            SetAnimationActive(&self->widgets[0], 1);
        }
    }
    SetEntryAnimation(&self->member_15158, 0, 0);
}
