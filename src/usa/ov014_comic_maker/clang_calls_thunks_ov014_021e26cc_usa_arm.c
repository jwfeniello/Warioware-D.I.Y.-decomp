/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Thunk_DestructComicHomeDeleting ov014_021e26cc_usa_virtual_thunk
#define Thunk_DrawSceneControls_021e26dc ov014_021e26dc_usa_virtual_thunk
#define Thunk_UpdateComicHome ov014_021e26ec_usa_virtual_thunk
#define Thunk_InitializeComicHome ov014_021e26fc_usa_virtual_thunk
#define Thunk_DestructComicHome ov014_021e270c_usa_virtual_thunk
#define DestructComicHome target_021de804
#define DestructComicHomeDeleting target_021dea80
#define InitializeComicHome target_021ded04
#define UpdateComicHome target_021deda0
#define DrawSceneControls_021dedfc target_021dedfc
/* NAMES END */
/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructComicHome(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DestructComicHomeDeleting(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 InitializeComicHome(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateComicHome(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021dedfc(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DestructComicHomeDeleting(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructComicHomeDeleting(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021e26dc(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021dedfc(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateComicHome(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateComicHome(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_InitializeComicHome(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return InitializeComicHome(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructComicHome(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructComicHome(ADJUSTED(object, -3), arg1, arg2, arg3);
}
