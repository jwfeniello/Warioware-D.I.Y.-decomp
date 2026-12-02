struct File {
  unsigned header[9], start, end;
  unsigned tail[7];
};
extern "C" {
extern char target_0219f920;
void target_02098a98(File *), target_020076b4(void *),
    target_02093e28(void *, unsigned), target_0200274c(void *),
    target_02098dc0(File *);
int target_02098d78(File *, const char *),
    target_02098f14(File *, void *, unsigned);
void *target_02002730(unsigned, int);
}

extern "C" void *main_02001248_usa_ReadFileIntoBuffer(const char *path,
                                                      void *data,
                                                      unsigned *length) {
  File file;
  target_02098a98(&file);
  int opened = target_02098d78(&file, path);
  target_020076b4(&target_0219f920);
  if (opened) {
    if (!*length)
      *length = file.end - file.start;
    if (!data)
      data = target_02002730(*length, 0);
    target_02093e28(data, *length);
    if (target_02098f14(&file, data, *length) != *length && data) {
      target_0200274c(data);
      data = 0;
    }
    target_02098dc0(&file);
  }
  return data;
}
