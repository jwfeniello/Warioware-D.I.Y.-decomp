/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayTransferSceneAnimation ov005_021fc584_usa_game_callback
#define IsTransferReceiveModeActive target_021ea9f4
#define GetScenePromptConfig target_0203a2dc
/* NAMES END */
class Owner;
typedef void (Owner::*Callback)();

struct Scene {
    unsigned char reserved[0x2588];
    Callback pending;
    unsigned char extra[0x25d8 - 0x2590];
    int selector;
};
extern "C" int IsTransferReceiveModeActive(Scene *);
extern "C" void GetScenePromptConfig(void *, int);
extern "C" void PlayTransferSceneAnimation(Scene *scene) {
    int id=8;
    switch (scene->selector) { case 0: break; case 1: id=15; break; case 2: id=22; break; }
    unsigned char *base=(unsigned char *)scene;
    GetScenePromptConfig(IsTransferReceiveModeActive(scene) ? base+0x278e0 : base+0x27750,id);
    scene->pending=0;
}
