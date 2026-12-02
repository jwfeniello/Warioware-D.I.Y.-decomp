typedef unsigned char u8;
struct Preview {
  u8 pad[0x28b04];
  int page;
};
extern "C" {
extern u8 target_0219f920[];
void target_02007188(void *, int, int);
}

extern "C" void main_0202c2e8_usa_AdvancePreviewPage(Preview *ui) {
  ++ui->page;
  {
    int *index = &ui->page;
    while (ui->page > 1)
      ui->page -= 2;
  }
  {
    int *index = &ui->page;
    while (ui->page < 0)
      ui->page += 2;
  }
  target_02007188(target_0219f920, ui->page * 0x3000, 0x3000);
}
