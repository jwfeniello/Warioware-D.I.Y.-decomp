/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DynamicCastSearch main_020b6154_usa_DynamicCastSearch
#define IsTypeInfoEqual target_020b6080
#define strcmp target_020ab570
#define DynamicCastSearch_data_020c87d8 target_020c87d8
#define DynamicCastSearch_data_020c87e8 target_020c87e8
/* NAMES END */
typedef unsigned char u8;
struct TypeInfo { void **vtbl; const char *name; };
struct Ctx { void *obj; void *t4; void *t8; void *pc; u8 b10, b11, b12, pad13; void *p14; u8 b18, b19, pad1a, pad1b; void *p1c; u8 b20, b21; };
extern "C" int IsTypeInfoEqual(void *, void *);
extern "C" int strcmp(const char *, const char *);
extern "C" void DynamicCastSearch(void *obj, int *type, Ctx *ctx);
extern "C" u8 DynamicCastSearch_data_020c87d8[];
extern "C" u8 DynamicCastSearch_data_020c87e8[];

#define SAME_KIND(r, K) ((r) == (TypeInfo *)(K) ? 1 : ((r) != 0 && (r)->name != 0) ? (strcmp(*(const char **)((r)->name + 4), *(const char **)(((TypeInfo *)(K))->name + 4)) == 0) : 0)

extern "C" void DynamicCastSearch(void *obj, int *type, Ctx *ctx)
{
    if (ctx->obj == obj && IsTypeInfoEqual(ctx->t4, type)) {
        if (ctx->b21) ctx->b12 = 1;
        void *p = ctx->p1c;
        if (p == 0) return;
        if (ctx->p14 == 0) ctx->p14 = p;
        else if (ctx->p14 != p) ctx->b19 = 1;
        if (ctx->b20) ctx->b18 = 1;
        return;
    }
    void *s1c = ctx->p1c;
    u8 s20 = ctx->b20;
    u8 s21 = ctx->b21;
    if (IsTypeInfoEqual(ctx->t8, type)) {
        if (ctx->pc == 0) ctx->pc = obj;
        else if (ctx->pc != obj) ctx->b11 = 1;
        if (ctx->b21) ctx->b10 = 1;
        ctx->p1c = obj;
        ctx->b20 = 1;
    }
    TypeInfo *r = (TypeInfo *)((u8 *)type[0] - 8);
    if (SAME_KIND(r, DynamicCastSearch_data_020c87d8)) {
        int n = type[3];
        u8 c20 = ctx->b20;
        u8 c21 = ctx->b21;
        int *e = type + 4;
        for (int i = 0; i < n; i++, e += 2) {
            if (!(e[1] & 2)) { ctx->b20 = 0; ctx->b21 = 0; }
            int f = e[1];
            u8 *base;
            if (!(f & 1)) base = (u8 *)obj + (f >> 8);
            else base = (u8 *)obj + *(int *)(*(u8 **)obj + (f >> 8));
            DynamicCastSearch(base, (int *)e[0], ctx);
            ctx->b20 = c20;
            ctx->b21 = c21;
        }
    } else if (SAME_KIND(r, DynamicCastSearch_data_020c87e8)) {
        DynamicCastSearch(obj, (int *)type[2], ctx);
    }
    ctx->p1c = s1c;
    ctx->b20 = s20;
    ctx->b21 = s21;
}
