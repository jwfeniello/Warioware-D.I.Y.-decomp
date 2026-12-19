/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartBoothSlide ov002_021e5650_usa_SetWidgetSlideOrigin_v0
#define gScreens target_020c94f4
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
/* NAMES END */
typedef unsigned char u8;

/* An x, y pair of words. */
struct Pair { int v[2]; };
/* The main screen's settings (gScreens[SCREEN_MAIN] of wwdiy/scene.h) with
 * the two pairs of words this code moves, probably BG2's affine positions:
 * 0x8C before the
 * BG2 matrix that SetMenuZoomScale writes (0x94-0xA0) and 0xAC after it.
 * SetMenuDisplayStateAndZoom clears both in the booth views. */
struct MainScreenAffine {
    u8 pad_0[16];
    int layers;            /* 0x10 ScreenSettings.layers */
    u8 pad_14[0x8C - 0x14];
    Pair current;          /* 0x8C */
    u8 pad_94[0xAC - 0x94];
    Pair origin;           /* 0xAC */
};
/* Not including wwdiy/shop.h: gScreens typed as ScreenSettings there
 * compiles differently, so the main screen is declared with this view. */
extern "C" {
extern MainScreenAffine gScreens;
short GetDisplayObjectX(u8 *), GetDisplayObjectY(u8 *);
}

/* Callback of a booth's arrows (step 13): turns on main BG2 and BG3, sets
 * the BG2 origin to minus the arrow's absolute position, and starts from
 * there moved one screen (192 or 256 pixels) against the arrow's
 * direction, so that the next booth slides in. */
extern "C" void StartBoothSlide(void *, u8 *arrow)
{
    MainScreenAffine *st = &gScreens;
    st->layers |= 12; /* BG2 and BG3 */
    st->origin.v[0] = -GetDisplayObjectX(arrow);
    st->origin.v[1] = -GetDisplayObjectY(arrow);
    st->current = st->origin;
    switch (arrow[188]) { /* MenuSprite.id: enum ShopArrow */
    case 7: /* SHOP_ARROW_UP */
        st->current.v[1] -= 192;
        break;
    case 8: /* SHOP_ARROW_DOWN */
        st->current.v[1] += 192;
        break;
    case 9: /* SHOP_ARROW_LEFT */
        st->current.v[0] -= 256;
        break;
    case 10: /* SHOP_ARROW_RIGHT */
        st->current.v[0] += 256;
        break;
    }
}
