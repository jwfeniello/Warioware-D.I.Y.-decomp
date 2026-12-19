/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_020b71c4 main_020b71c4_usa_InitEventCallbacks
#define gSceneSteps target_020c1478
#define gNoCallback target_020bfc00
#define gPromptButton0Layout target_020c173c
#define gPromptButton1Layout target_020c177c
#define gPromptButton2Layout target_020c17bc
#define gPromptButton3Layout target_020c17fc
#define gPromptButton4Layout target_020c167c
#define gPromptButton5Layout target_020c16bc
#define gPromptButton6Layout target_020c16fc
/* NAMES END */
/* gSceneSteps and the layouts of the prompt window's buttons, see
 * wwdiy/scene.h. The table holds pointers to member functions of the scene;
 * the buttons call them through their receiver, a base 56 bytes into it, which
 * is why the types are spelled out here. */
struct SceneStart {
    char unused[56];
};

struct Receiver {
    int value;
    void function();
};

struct Scene : SceneStart, Receiver {
};

typedef void (Scene::*SceneStep)();
typedef void (Receiver::*ReceiverStep)();

/* enum SceneStep of wwdiy/scene.h names most of these. Declared as an
 * array of one table, because a plain table gives another order of the loads. */
struct SceneStepTable {
    SceneStep steps[53];
};

/* A layout record (MenuLayout in wwdiy/menu_ui.h) of 0x40 bytes. */
struct PromptButtonLayout {
    char unused00[0x18];
    SceneStep step;                /* 0x18 */
    SceneStep draw;                /* 0x20 none */
    SceneStep hold;                /* 0x28 */
    SceneStep press;               /* 0x30 */
    ReceiverStep release;          /* 0x38 */
};

extern "C" {
extern SceneStepTable gSceneSteps[];
extern SceneStep gNoCallback;
extern PromptButtonLayout gPromptButton0Layout[];
extern PromptButtonLayout gPromptButton1Layout[];
extern PromptButtonLayout gPromptButton2Layout[];
extern PromptButtonLayout gPromptButton3Layout[];
extern PromptButtonLayout gPromptButton4Layout[];
extern PromptButtonLayout gPromptButton5Layout[];
extern PromptButtonLayout gPromptButton6Layout[];
}

#define SET_LAYOUT(layout, stepIndex, holdIndex, pressIndex, releaseIndex) \
    layout[0].step = gSceneSteps[0].steps[stepIndex]; \
    layout[0].draw = none; \
    layout[0].hold = gSceneSteps[0].steps[holdIndex]; \
    layout[0].press = gSceneSteps[0].steps[pressIndex]; \
    layout[0].release = static_cast<ReceiverStep>(gSceneSteps[0].steps[releaseIndex])

/* Puts the callbacks into the layouts of the seven prompt buttons before main
 * runs: the compiler cannot place converted member pointers in the data. */
extern "C" void __sinit_020b71c4() {
    SceneStep none = gNoCallback;
    SET_LAYOUT(gPromptButton0Layout, 16, 28, 6, 33);
    SET_LAYOUT(gPromptButton1Layout, 30, 5, 17, 15);
    SET_LAYOUT(gPromptButton2Layout, 10, 11, 14, 20);
    SET_LAYOUT(gPromptButton3Layout, 18, 19, 4, 9);
    SET_LAYOUT(gPromptButton4Layout, 1, 8, 27, 3);
    SET_LAYOUT(gPromptButton5Layout, 45, 46, 0, 52);
    SET_LAYOUT(gPromptButton6Layout, 50, 49, 48, 47);
}
