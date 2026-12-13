/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForShipSave ov016_021e1fcc_usa_game_callback
/* NAMES END */
/* The ship screen as the C++ compiler sees it: the scene base before its
 * control at +0x38 (CallbackBase), so that converting a pointer to a member
 * of the scene to one of the control lowers the adjustment by 0x38 (stored
 * as SCENE_CALLBACK_ADJUST in wwdiy/ship_screen.h). The class shapes give
 * the retail code; they stand for ShipScreen, ShipList and gShipCallbacks. */
struct Primary { unsigned char pad[56]; };
struct CallbackBase { int state; };
struct Owner : Primary, CallbackBase {};
typedef void (Owner::*OwnerMethod)();
typedef void (CallbackBase::*Callback)();

/* The control whose `done` (0xB4) ran. */
struct EventArgs { unsigned char pad[0xb4]; Callback pending; };
/* ShipScreen up to conveyorList.step (0x72DC). */
struct Scene { unsigned char pad[0x72dc]; Callback current; };
/* gShipCallbacks up to entry 37 (SHIP_CB_WAIT_SAVED, byte 0x128). */
struct CallbackTable { unsigned char pad[0x128]; OwnerMethod method; };
extern "C" CallbackTable target_021e53f0;

/* SHIP_CB_CONVEYOR_RUNNING, the control's `done` 60 frames into the
 * conveyor: clears it and makes conveyorList's step SHIP_CB_WAIT_SAVED, so
 * every frame checks whether the save has ended. */
extern "C" void WaitForShipSave(Scene *scene, EventArgs *args) {
    args->pending = 0;
    scene->current = static_cast<Callback>(target_021e53f0.method);
}
