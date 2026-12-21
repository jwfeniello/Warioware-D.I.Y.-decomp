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
