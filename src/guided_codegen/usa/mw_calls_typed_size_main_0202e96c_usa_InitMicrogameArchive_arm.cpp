typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020b7d00[];
int target_0202da58(u8 *);
void target_02095568(int, void *, int), target_020304f0(u8 *),
    target_020956d8(const void *, void *, int), target_020302c0(u8 *);
}
struct Track {
  u8 bytes[0x114];
};
struct Music {
  u8 header[7];
  Track tracks[2];
};
struct Game {
  u8 prefix[0xb95a];
  Music music;
};

extern "C" int main_0202e96c_usa_InitMicrogameArchive(u8 *game,
                                                      const u8 *author, int id,
                                                      int date) {
  int i;
  if (target_0202da58(game))
    return 0;
  target_02095568(0, game, 0x10000);
  target_020304f0(game);
  target_020956d8(target_020b7d00, game + 8, 8);
  *(u16 *)game = 17;
  *(u16 *)(game + 2) = 17;
  game[0xa4] = 0;
  game[0xb95b] = 6;
  target_020956d8(author, game + 0xda, 6);
  *(u16 *)(game + 0xe0) = id;
  *(int *)(game + 0xe4) = date;
  target_020302c0(game);
  game[0xb95c] = 1;
  game[0xb960] = 1;
  game[0xb95b] = 6;
  game[0xb95a] = 0;
  Music *music = &((Game *)game)->music;
  for (i = 0; i < 2; i++)
    music->tracks[i].bytes[0x110] = 1;
  for (int i = 0; i < 5; i++)
    game[0xf680 + i] = 1;
  return 1;
}
