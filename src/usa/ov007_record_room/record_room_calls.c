typedef unsigned int u32;

 target_021defec();
 ReleaseRecordRoomResources();

/* Thunks of the scene's virtual slots: the scene's setup (SetUpRecordPlayer)
 * and ReleaseRecordRoomResources. */
void CallSetUpRecordPlayer(void) {
    target_021defec();
}

/* The other thunk: the scene has ended. */
void CallReleaseRecordRoom(void) {
    ReleaseRecordRoomResources();
}
