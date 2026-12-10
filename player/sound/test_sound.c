/* Render sound archive sequences through the native sound stack to a WAV.
   test_sound <sdat> <out.wav> <seqarc> <index> [frames]  */
#include <stdio.h>
#include <stdlib.h>
int snd_host_init(const char *sdat, const char *wav);
void snd_host_frame(void), snd_host_output(void), snd_host_close(void);
int NNS_SndArcPlayerStartSeqArc(void *handle, int seqArcNo, int index);
void NNS_SndHandleInit(void *handle);
int main(int argc, char **argv) {
    if (argc < 5) return 1;
    if (!snd_host_init(argv[1], argv[2])) { printf("init failed\n"); return 1; }
    static unsigned handle[4];
    NNS_SndHandleInit(handle);
    int ok = NNS_SndArcPlayerStartSeqArc(handle, atoi(argv[3]), atoi(argv[4]));
    int frames = argc > 5 ? atoi(argv[5]) : 120;
    for (int i = 0; i < frames; ++i) { snd_host_frame(); snd_host_output(); }
    snd_host_close();
    printf("started %d\n", ok);
    return 0;
}
