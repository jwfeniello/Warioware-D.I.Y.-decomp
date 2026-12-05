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
extern SlideState target_020c94f4;
short target_0200eed4(u8 *), target_0200eeec(u8 *);
}

extern "C" void ov002_021e5650_usa_SetWidgetSlideOrigin_v0(void *, u8 *widget)
{
    SlideState *st = &target_020c94f4;
    st->flags |= 12;
    st->origin.v[0] = -target_0200eed4(widget);
    st->origin.v[1] = -target_0200eeec(widget);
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
