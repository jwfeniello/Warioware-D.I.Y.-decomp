typedef unsigned int u32;

 target_021defec();
 ShutdownSceneResources_021e009c();

/* Thunks of the scene's virtual slots: the scene's setup (SetUpRecordPlayer)
 * and ShutdownSceneResources_021e009c. */
void CallSetUpRecordPlayer(void) {
    target_021defec();
}

/* The other thunk: the scene has ended. */
void CallReleaseRecordRoom(void) {
    ShutdownSceneResources_021e009c();
}
