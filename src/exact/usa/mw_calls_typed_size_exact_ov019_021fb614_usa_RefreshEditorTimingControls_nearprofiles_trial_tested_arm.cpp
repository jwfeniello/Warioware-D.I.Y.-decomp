/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorRangeControls ov019_021fb614_usa_RefreshEditorTimingControls_v0
#define SetEntryAnimation target_02011960
#define UpdateEditorTimelineCounter target_021fb778
#define Abs_020a7c48 target_020a7c48
/* NAMES END */
typedef unsigned char u8;
struct Flag { u8 enabled : 1; };
extern "C" {
extern u8 *target_021cb850;
void SetEntryAnimation(u8 *, int, int), UpdateEditorTimelineCounter(u8 *, u8 *, u8 *, int);
int Abs_020a7c48(int);
extern u8 target_021cad24[], target_021a2d24[];
}

#define MODE() ((*(u8 **)(target_021a2d24 + 0x28b2c))[0xe605])

extern "C" void RefreshEditorRangeControls(u8 *s)
{
    int mode = MODE() == 1;
    SetEntryAnimation(s + 116744, 0, mode);
    SetEntryAnimation(s + 116008, 0, mode);
    if (MODE() == 1) {
        *(short *)(s + 0x1c840) = 3;
        *(short *)(s + 0x1d850) = 3;
    } else {
        *(short *)(s + 0x1c840) = 0;
        *(short *)(s + 0x1d850) = 0;
    }
    SetEntryAnimation(s + 120856, 0, mode);
    SetEntryAnimation(s + 120120, 0, mode);
    UpdateEditorTimelineCounter(s, s + 117480, s + 117848, *(short *)(s + 178222));
    UpdateEditorTimelineCounter(s, s + 121592, s + 122328, *(short *)(s + 178222));
    UpdateEditorTimelineCounter(s, s + 121960, s + 124384, *(short *)(s + 178226));
    if (MODE() == 1) {
        ((Flag *)(s + 0x1e60c))->enabled = Abs_020a7c48(*(short *)(s + 0x2b82e) - *(short *)(s + 0x2b832)) >= 14;
    } else {
        ((Flag *)(s + 0x1e60c))->enabled = Abs_020a7c48(*(short *)(s + 0x2b82e) - *(short *)(s + 0x2b832)) >= 7;
    }
}
