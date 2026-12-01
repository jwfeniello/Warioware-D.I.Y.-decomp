class Owner;
typedef void (Owner::*Callback)();

struct Scene {
    unsigned char reserved[0x2588];
    Callback pending;
    unsigned char extra[0x25d8 - 0x2590];
    int selector;
};
extern "C" int target_021ea9f4(Scene *);
extern "C" void target_0203a2dc(void *, int);
extern "C" void ov005_021fc584_usa_game_callback(Scene *scene) {
    int id=8;
    switch (scene->selector) { case 0: break; case 1: id=15; break; case 2: id=22; break; }
    unsigned char *base=(unsigned char *)scene;
    target_0203a2dc(target_021ea9f4(scene) ? base+0x278e0 : base+0x27750,id);
    scene->pending=0;
}
