/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InspectRelease ov005_021e3c58_usa_InspectRelease
#define ReleaseTileBuffer target_02008dec
#define ReleaseImageBuffer target_01ff8364
#define gMessageBank target_021a2760
#define DestroySceneWidgetResources target_02035ad4
#define FreeHeapLocked target_0200274c
#define FreeMessageBank target_0200c390
#define ReleaseShelf target_0203dc58
#define ReplaceOwnedObject_021e3c24 target_021e3c24
#define ClearSceneSlots target_021e3e18
#define ReleaseTransferBufferLock target_02203438
#define ReleaseKeyboardSprites target_0203b2e8
#define FreeDynamicBuffer target_020079c0
/* NAMES END */
typedef unsigned char u8;

struct SceneWidget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void release();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void clear();
};

extern "C" {
extern u8 gMessageBank[];
void DestroySceneWidgetResources(u8 *), ReleaseImageBuffer(u8 *), ReleaseTileBuffer(u8 *),
    FreeHeapLocked(void *), ReleaseKeyboardSprites(u8 *), FreeMessageBank(u8 *, int);
}

extern "C" {
void FreeDynamicBuffer(u8 *), ReleaseShelf(u8 *);
}

struct Layer {
    u8 data[20];
};

typedef void (Layer::*Method)();
extern "C" {
extern u8 target_02205fa0[];
void ReplaceOwnedObject_021e3c24(u8 *, int), ClearSceneSlots(u8 *), ReleaseTransferBufferLock(u8 *);
}

inline void releaseLayers(Layer *first, Layer *last, Method callback) {
    while (first != last) {
        (first->*callback)();
        ++first;
    }
}

extern "C" void InspectRelease(u8 *scene) {
    DestroySceneWidgetResources(scene);
    for (int i = 0; i < 4; i++)
        ReleaseTileBuffer(scene + 0x2887c + 20 * i);
    Layer *p = (Layer *)(scene + 0x288cc);
    Layer *last = (Layer *)(scene + 0x2891c);
    Method a = *(Method *)(target_02205fa0 + 0x220);
    Method method = a;
    while (p != last) {
        (p->*method)();
        ++p;
    }
    ReleaseTileBuffer(scene + 0x28ad4);
    ReleaseTileBuffer(scene + 0x28ae8);
    ReleaseTileBuffer(scene + 0x28afc);
    ReleaseTileBuffer(scene + 0x28b10);
    ReleaseTileBuffer(scene + 0x28b24);
    ReleaseTileBuffer(scene + 0x28b38);
    ReleaseTileBuffer(scene + 0x28b4c);
    ReleaseTileBuffer(scene + 0x28b60);
    ReleaseTileBuffer(scene + 0x28b74);
    ReleaseShelf(scene + 0x191f4);
    ReplaceOwnedObject_021e3c24(scene + 0x22bd8, 0);
    ReleaseImageBuffer(scene + 0x28b88);
    ReleaseImageBuffer(scene + 0x28bd8);
    ReleaseImageBuffer(scene + 0x28c28);
    ReleaseImageBuffer(scene + 0x28c78);
    ((SceneWidget *)(scene + 0x22bdc))->clear();
    ((SceneWidget *)(scene + 0x38))->release();
    ClearSceneSlots(scene);
    if (*(void **)(scene + 0x2528)) {
        FreeHeapLocked(*(void **)(scene + 0x2528));
        *(void **)(scene + 0x2528) = 0;
    }
    FreeMessageBank(gMessageBank, 7);
    ReleaseTransferBufferLock(scene);
}