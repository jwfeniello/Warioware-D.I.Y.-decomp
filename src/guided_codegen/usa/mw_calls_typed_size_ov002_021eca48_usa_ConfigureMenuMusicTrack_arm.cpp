typedef unsigned char u8;
extern "C" {
extern u8 target_021ed43c[];
extern signed char target_021ed434[];
void target_0208e9f8(u8 *, int, int, int, int, int), target_0208c368(u8 *, int),
    target_0208c3d0(u8 *, int, int), target_0208c3f0(u8 *, int),
    target_0208c3b0(u8 *, int, int);
int target_020346b8(int, int), target_02034698(int, int);
}
struct Player {
  u8 state[8];
};
struct Scene {
  u8 pad[0x2ea3c];
  Player handles[5];
};

extern "C" void ov002_021eca48_usa_ConfigureMenuMusicTrack(
    u8 *scene, u8 *settings, u8 *sequence, int player, int track, int base) {
  int vol;
  int pan;
  int index = (sequence + track)[266];
  u8 *handle = scene + 0x2ea3c + track * 8;
  target_0208e9f8(handle, player, -1, -1, index / 8, base + 25 * (index % 8));
  vol = (sequence + track)[256];
  pan = (sequence + track)[261];
  target_0208c368(handle, target_021ed43c[vol]);
  target_0208c3d0(handle, 65535, target_021ed434[pan]);
  int speed = settings[1];
  int tempo = speed == -1 ? 120 : 60 + 10 * speed;
  int pitch = target_020346b8(tempo, 0);
  int scale = target_02034698(tempo, 0);
  target_0208c3f0((u8 *)&((Scene *)scene)->handles[track], scale);
  target_0208c3b0((u8 *)&((Scene *)scene)->handles[track], 65535, pitch);
}
