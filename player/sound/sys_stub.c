/* ARM7 system services the sound driver calls that do not affect the
   generated sound (speaker bias ramps, power-management amp control,
   the interval timer that the host clock replaces). Declared without the
   SDK headers so their exact prototypes do not matter. */
void SVC_ResetSoundBias() {}
void SVC_SetSoundBias() {}
void PMi_ResetControl() {}
void PMi_SetControl() {}
unsigned long long OS_MilliSecondsToTicks(unsigned long long ms) { return ms * 33513982ull / 64 / 1000; }
void SND_StartIntervalTimer(void) {}
void SND_StopIntervalTimer(void) {}
void SNDi_LockMutex(void) {}
void SNDi_UnlockMutex(void) {}
