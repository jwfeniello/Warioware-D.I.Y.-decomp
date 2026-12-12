/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectSelectorButtons ov019_021f8a94_usa_field_method_members_raw
#define SetEntryAnimation target_02011960_a3
#define IsObjectRuleSlotUsed target_02030a34_a3
#define SetControlVisibility target_0200ea20_a2
#define IsObjectSlotUsed target_02030964_a2
#define IsObjectFollowChainClear target_02206288_a3
#define MoveControlToControl target_0200ef78_a2
#define MoveSpriteToObjectPos target_0200f144_a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 IsObjectSlotUsed(s32, s32);
extern "C" s32 IsObjectRuleSlotUsed(void *, s32, s32);
extern "C" s32 IsObjectFollowChainClear(void *, s32, s32);
extern "C" u8 target_021cb850[];
extern "C" void SetControlVisibility(void *, s32);
extern "C" void MoveControlToControl(void *, void *);
extern "C" void MoveSpriteToObjectPos(void *, void *, u16, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);

struct Entry {
    u8 pad0[0x20];
    u8 low20 : 7;
    u8 hidden : 1;
    u8 pad21[0x164 - 0x21];
    u16 low164 : 12;
    u16 state : 4;
    u8 pad166[0x170 - 0x166];
};

struct Owner {
    u8 reserved_0[0xaad0];
    Entry entries[32];
    u8 reserved_d8d0[0x2b768 - 0xd8d0];
    s32 field_2b768;
    u8 reserved_2b76c[168];
    s32 field_2b814;
};

extern "C" void UpdateObjectSelectorButtons(Owner *owner, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    int i;
    Entry *e;
    Entry *icon;
    i = 0;
    do {
        icon = &owner->entries[i + 0x11];
        SetControlVisibility(icon, IsObjectRuleSlotUsed(*(u32 **)target_021cb850, i, 0));
        if (IsObjectSlotUsed((int)*(u32 **)target_021cb850, i) == 0) {
            icon = &owner->entries[i + 1];
            SetEntryAnimation(icon, 1, 0);
            icon->hidden = 1;
            icon->state = 0;
        } else if (arg3 == 0 && i == owner->field_2b768) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 1;
            icon->state = 1;
        } else if (arg6 != 0 && IsObjectFollowChainClear(owner, owner->field_2b768, i) == 0) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 2;
            icon->state = 2;
        } else if (arg5 == 0 && IsObjectRuleSlotUsed(*(u32 **)target_021cb850, i, 0) == 0) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 2;
            icon->state = 2;
        } else if (arg4 == 0 && IsObjectRuleSlotUsed(*(u32 **)target_021cb850, i, 0) != 0) {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 1;
            e->state = 2;
            icon->state = 2;
        } else {
            e = &owner->entries[i + 1];
            SetEntryAnimation(e, 0, 0);
            e->hidden = 0;
            e->state = 0;
            icon->state = 0;
            if (arg2 != 0 && owner->field_2b814 == -1)
                owner->field_2b814 = i;
        }
        i++;
    } while (i < 0xf);
    SetControlVisibility(&owner->entries[16], owner->field_2b814 != -1);
    int sel = owner->field_2b814;
    if (sel != -1) {
        if (arg1 != 0)
            MoveSpriteToObjectPos(&owner->entries[16], &owner->entries[sel + 1], 8, 4);
        else
            MoveControlToControl(&owner->entries[16], &owner->entries[sel + 1]);
    }
}
