/* Virtual calls that arrive through a secondary base of an object with a
 * virtual base: each adjusts `object` by the offset kept before its vtable
 * (word -3, -4, ... is the entry of the method) and goes on to the method. */
typedef unsigned int u32;
typedef int s32;

/* `object` seen as the class the method belongs to. */
#define ADJUSTED(object, entry) ((char *)(object) + (*(const s32 *const *)(object))[entry])

extern u32 DestructShopScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DeletingDestructShopScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 StartShopScene(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 UpdateShopFrame(void *object, u32 arg1, u32 arg2, u32 arg3);
extern u32 DrawSceneControls_021dff70(void *object, u32 arg1, u32 arg2, u32 arg3);

u32 Thunk_DeletingDestructShopScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DeletingDestructShopScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}

u32 Thunk_DrawSceneControls_021ed1ec(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DrawSceneControls_021dff70(ADJUSTED(object, -8), arg1, arg2, arg3);
}

u32 Thunk_UpdateShopFrame(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return UpdateShopFrame(ADJUSTED(object, -6), arg1, arg2, arg3);
}

u32 Thunk_StartShopScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return StartShopScene(ADJUSTED(object, -4), arg1, arg2, arg3);
}

u32 Thunk_DestructShopScene(void *object, u32 arg1, u32 arg2, u32 arg3) {
    return DestructShopScene(ADJUSTED(object, -3), arg1, arg2, arg3);
}
