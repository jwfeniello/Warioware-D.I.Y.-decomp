void IsFriendRecordUsed();

/* Game-side wrapper of the Wi-Fi Connection worker: bit 0 of the network
 * status flags for `friend` (GetFriendRecordFlags); the holder is not
 * used. */
void Transfer_IsFriendRecordUsed(int holder, int friend) {
    IsFriendRecordUsed(friend);
}
