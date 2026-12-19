/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMicInputSampling main_020183a4_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define StopMicInputSampling main_020183dc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define StartMicSampling target_02017888
#define StopMicSampling target_020178dc
/* NAMES END */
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
