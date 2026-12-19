/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorObjectListEntries ov019_021ebe20_usa_UpdateEditorObjectListEntries
#define SetControlVisibility target_0200ea20
#define gSaveWriteRecord target_021cb850
#define GetAbsoluteY target_0200eeec
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawObjectLabelText target_021f17e0
#define GetObjectName target_02030f94
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
typedef unsigned char u8;

struct Widget {
    u8 before[22];
    short y;
    u8 gap[34];
    short dy;
    u8 pad[140], anim[156];
    unsigned short bits : 12, palette : 4;
    u8 tail[10];
};

extern "C" {
extern u8 *gSaveWriteRecord;
int CountActiveMicrogameObjects(u8 *);
short GetAbsoluteY(void *);
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, short),
    DrawObjectLabelText(u8 *, int, void *, void *, int);
void *GetObjectName(u8 *, int);
}

extern "C" void UpdateEditorObjectListEntries(u8 *s) {
    int count = CountActiveMicrogameObjects(gSaveWriteRecord), selected;
    {
        selected = 0;
        for (;;) {
            if (!(selected < count))
                break;
            if (*(int *)(s + 0x2b768) == *(signed char *)(s + 0x2b74d + selected))
                break;
            ++selected;
        }
    }
    unsigned tick = (*(unsigned *)(s + 68) >> 12) % count;
    if (count > 0)
        for (int i = 0; i < count; ++i) {
            signed char obj = *(signed char *)(s + 0x2b74d + i);
            Widget *name = &((Widget *)(s + 0x25e00))[obj];
            Widget *icon = &((Widget *)(s + 0x24870))[obj];
            if (i == selected)
                (&((Widget *)(s + 0x232e0))[obj])->palette = 0;
            else if (*(short *)(s + obj * 368 + 0x24886) + icon->dy > 60) {
                (&((Widget *)(s + 0x232e0))[obj])->palette = 2;
                SetSpriteAnimationIndex(icon->anim, 218);
                if (tick == i)
                    DrawObjectLabelText(s, obj, name, GetObjectName(gSaveWriteRecord, obj), 14);
            } else {
                (&((Widget *)(s + 0x232e0))[obj])->palette = 2;
                SetSpriteAnimationIndex(icon->anim, 218);
                if (tick == i)
                    DrawObjectLabelText(s, obj, name, GetObjectName(gSaveWriteRecord, obj), 12);
            }
            if (GetAbsoluteY((&((Widget *)(s + 0x232e0))[obj])) < 20 ||
                GetAbsoluteY((&((Widget *)(s + 0x232e0))[obj])) > 100) {
                SetControlVisibility(icon, 0);
                SetControlVisibility((&((Widget *)(s + 0x232e0))[obj]), 0);
                SetControlVisibility(name, 0);
            } else {
                SetControlVisibility(icon, 1);
                SetControlVisibility((&((Widget *)(s + 0x232e0))[obj]), 1);
                SetControlVisibility(name, 1);
            }
        }
}