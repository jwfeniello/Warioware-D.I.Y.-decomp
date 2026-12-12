/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadPreviewCanvasResources main_020334c4_usa_palette_setup
#define LoadSceneResourceDefault target_02007a58
#define InitCanvasSurface target_01ff82f0
#define LoadTwoResources target_0200136c
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define InitPreviewDescriptor target_02016854
/* NAMES END */
typedef unsigned int u32;

typedef _Bool bool;
typedef struct st_20334c4_1 {
    char padding_0[256];
    unsigned short field_100;
} st_20334c4_1;

typedef struct st_20334c4_0 {
    char padding_0[4096];
    char field_1000;
    char padding_1001[127];
    char field_1080;
    char padding_1081[11];
    char field_108c;
    char padding_108d[95];
    char field_10ec;
    char padding_10ed[19];
    unsigned short field_1100;
    char padding_1102[106];
    char field_116c;
    char padding_116d[11];
    int field_1178;
} st_20334c4_0;

extern int InitCanvasSurface();
extern int LoadTwoResources();
extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int LoadSceneResourceDefault();
extern int InitPreviewDescriptor();

extern const char target_020c0f50[]; /* Menu/Misc */

extern const char target_020c0f5c[]; /* BNorm.NCLR */

extern const char target_020c0f68[]; /* BNega.NCLR */

void LoadPreviewCanvasResources(st_20334c4_0 *a0)
{
    unsigned int v0;  
    unsigned int v1;  
    st_20334c4_1 *v3;  

    LoadTwoResources(target_020c0f50);
    v0 = 14;
    do
    {
        v1 = v0;
        a0->padding_0[212 + 280 * v1] = v1;
        v0 = v1 - 1;
    } while ((int)(v1 - 1) >= 0);
    LoadSceneResourceDefault(&a0->field_1080, target_020c0f5c, 0);
    LoadSceneResourceDefault(&a0->field_108c, target_020c0f68, 0);
    a0->field_1100 = 0;
    InitCanvasSurface(&a0->field_10ec, 24, 16);
    InitPreviewDescriptor(&a0->field_116c, &a0->field_10ec, 23, 1);
    v3 = (st_20334c4_1 *)(&a0->field_1000);
    if (*(int *)&v3[1].padding_0[118])
    {
        FreeHeapLocked(*(int *)&v3[1].padding_0[118]);
        a0->field_1178 = 0;
    }
    a0->field_1178 = (unsigned int)AllocWithFlags(0x8000, 0);
    return;
}
