/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneCallbackClearPending ov016_021e1fcc_usa_game_callback
/* NAMES END */
struct Primary { unsigned char pad[56]; };
struct CallbackBase { int state; };
struct Owner : Primary, CallbackBase {};
typedef void (Owner::*OwnerMethod)();
typedef void (CallbackBase::*Callback)();

struct EventArgs { unsigned char pad[0xb4]; Callback pending; };
struct Scene { unsigned char pad[0x72dc]; Callback current; };
struct CallbackTable { unsigned char pad[0x128]; OwnerMethod method; };
extern "C" CallbackTable target_021e53f0;

extern "C" void SetSceneCallbackClearPending(Scene *scene, EventArgs *args) {
    args->pending = 0;
    scene->current = static_cast<Callback>(target_021e53f0.method);
}
