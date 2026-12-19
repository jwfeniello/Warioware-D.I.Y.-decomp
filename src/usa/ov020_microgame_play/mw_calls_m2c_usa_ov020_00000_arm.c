/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShutdownSceneThread ov020_021df250_usa_m2c
#define TailCallLocalFunc_021df25c ov020_021df25c_usa_m2c
#define CallSetupSceneObjectsA ov020_021df26c_usa_m2c
#define ShutdownSceneThread target_021e08a8
#define StartPlaySession target_021e32fc
#define InitPlayScene target_021df314
/* NAMES END */
typedef struct MicrogamePlay MicrogamePlay;

void InitPlayScene(MicrogamePlay *play);
void ShutdownSceneThread(MicrogamePlay *play);
void StartPlaySession(MicrogamePlay *play);

/* Scene vtable slot 12: ShutdownSceneThread. */
void CallShutdownSceneThread(MicrogamePlay *play) {
    ShutdownSceneThread(play);
}

/* Scene vtable slot 13: the large routine at 021df314 (not matched). */
void TailCallLocalFunc_021df25c(MicrogamePlay *play) {
    InitPlayScene(play);
}

/* Scene vtable slot 44: StartPlaySession. */
void CallSetupSceneObjectsA(MicrogamePlay *play) {
    StartPlaySession(play);
}
