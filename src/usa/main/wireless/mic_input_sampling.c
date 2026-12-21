#include "wwdiy/mic_input.h"

void StartMicSampling(MicInput *mic);
void StopMicSampling(MicInput *mic);

/* Starts the sampling of the microphone, unless it runs already. */
void StartMicInputSampling(MicInput *mic)
{
    if (mic->enabled != 0) {
        return;
    }
    StartMicSampling(mic);
    mic->enabled = 1;
}

/* Stops the sampling of the microphone, if it runs. */
void StopMicInputSampling(MicInput *mic)
{
    if (mic->enabled == 0) {
        return;
    }
    StopMicSampling(mic);
    mic->enabled = 0;
}
