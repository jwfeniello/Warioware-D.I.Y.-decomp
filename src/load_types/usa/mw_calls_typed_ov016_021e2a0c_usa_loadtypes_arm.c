/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSceneDisplayWidget ov016_021e2a0c_usa_loadtypes
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef _Bool bool;
typedef struct st_21e2a0c_0 {
    char padding_0[36];
    char field_24;
    char padding_25[7];
    u8 field_2c;
    char padding_2d[11];
    short field_38;
} st_21e2a0c_0;

extern int StartWidgetMotionDefault();
extern int StartWidgetMotion();
extern int UpdateAnimationTimer();

void AnimateSceneDisplayWidget(unsigned int a0, st_21e2a0c_0 *a1, unsigned int a2)
{
    UpdateAnimationTimer(&a1->field_24);
    if (a2)
    {
        StartWidgetMotionDefault(&a1->field_24, 0, -0x1, -0xff, 0, 4);
        StartWidgetMotionDefault(&a1->field_24, 12, -0x1, 0, 0, 0);
    }
    else
    {
        StartWidgetMotionDefault(&a1->field_24, 0, -0x1, a1->field_38, 0, 2);
        StartWidgetMotion(&a1->field_24, 8, -0x1, -0xff, 0, 0, 254);
    }
    a1->field_2c = a1->field_2c & ~0x1u;
    return;
}

