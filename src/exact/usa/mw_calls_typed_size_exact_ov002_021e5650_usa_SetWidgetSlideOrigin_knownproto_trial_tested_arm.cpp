/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeWidgetAbsoluteBounds ov002_021e5650_usa_SetWidgetSlideOrigin_v0
#define gScreens target_020c94f4
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
typedef unsigned char u8;
struct Pair { int v[2]; };
struct SlideState {
    u8 pad_0[16];
    int flags;
    u8 pad_14[140 - 20];
    Pair current;
    u8 pad_94[172 - 148];
    Pair origin;
};
extern "C" {
extern SlideState gScreens;
short GetAbsoluteX(u8 *), GetAbsoluteY(u8 *);
}

extern "C" void ComputeWidgetAbsoluteBounds(void *, u8 *widget)
{
    SlideState *st = &gScreens;
    st->flags |= 12;
    st->origin.v[0] = -GetAbsoluteX(widget);
    st->origin.v[1] = -GetAbsoluteY(widget);
    st->current = st->origin;
    switch (widget[188]) {
    case 7:
        st->current.v[1] -= 192;
        break;
    case 8:
        st->current.v[1] += 192;
        break;
    case 9:
        st->current.v[0] -= 256;
        break;
    case 10:
        st->current.v[0] += 256;
        break;
    }
}
