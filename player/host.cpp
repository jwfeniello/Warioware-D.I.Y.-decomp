// Native host for the decompiled WarioWare: D.I.Y. microgame engine.
//
// Loads a microgame (.GP from the ROM's file system, or a raw 64 KB game),
// sets up a MicrogameRuntime the way the game's player scene does, and runs
// the engine once per 60 Hz frame. The engine reports what to draw through
// the Display interface; this file implements it with a Win32 window.
//
//   wwdiy_player.exe <game.GP | game.bin> [--frames N --dump out.bmp]
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "wwdiy/microgame.h"

extern "C" {
// Engine entry points (mapped to the decompiled functions by build.py).
void target_020346c0(int *clock);                            // construct the timer
void target_01ff9ccc(MicrogameRuntime *, unsigned seed);     // ResetMicrogameRuntime
void target_01ff9e48(MicrogameRuntime *);                    // DecodeMicrogameRulesAndInitializeObjects
void target_01ffae8c(MicrogameRuntime *);                    // UpdateMicrogameInputAndSimulation
// Game data accessors.
int target_02030fec(u8 *game, int object);                   // object size code
u8 *target_020314c0(u8 *game, int object, int art, int frame);  // frame tiles
int target_020313b4(u8 *game);                               // active object count
int target_02031618(u8 *game, int i);                        // object by draw order
int target_02030964(u8 *game, int object);                   // object exists
int target_02030a34(u8 *game, int object, int rule);         // rule has actions
// The microgame screen's sound methods (decompiled; Display slots 15-20).
void target_02033c84(u8 *scene, int step, int tempo, int mirror);  // PlayMicrogameMusicStep
void target_02033ed4(u8 *scene);                             // fade out the music players
void target_02033f14(u8 *scene, int sound, int x);           // play an action's sound effect
void target_0203411c(u8 *scene);                             // win jingle
void target_02034144(u8 *scene);                             // lose jingle
extern unsigned char target_0219f010[];                      // game settings (+0xd0: sound on)
// Native sound stack (player/sound).
int snd_host_init(const char *sdat, const char *wav);
void snd_host_frame(void), snd_host_output(void), snd_host_close(void);
int NNS_SndArcPlayerStartSeq(void *handle, int seq);
// PlaySoundEffect(handle, seq): a one-instruction wrapper in the game.
void target_02005ba4(void *handle, int seq) {
    int ok = NNS_SndArcPlayerStartSeq(handle, seq);
    if (getenv("WWDIY_DEBUG")) printf("start sequence %d -> %d\n", seq, ok);
}
// Palettes from the ROM (GPBaseB/GPBaseO.NCLR), written by build.py.
extern unsigned short wwdiy_palette_bg[16], wwdiy_palette_obj[16];
}

enum { PLAY_W = 192, PLAY_H = 128, SCALE = 4 };

// Display slots the engine does not use still need bodies so the vtable exists.
void Display::slot0() {}
void Display::slot1() {}
void Display::slot2() {}
void Display::slot3() {}
void Display::slot4() {}
void Display::slot5() {}
void Display::slot6() {}
void Display::slot7() {}
void Display::tick(int) {}
void Display::slot9() {}
void Display::drawObject(int, int, int, int, int, int) {}
void Display::slot11() {}
int Display::touched() { return 0; }
int Display::touchX() { return -1; }
int Display::touchY() { return -1; }
void Display::update(int, int, int) {}
void Display::timeout() {}
void Display::playSound(int, int) {}
void Display::effect(int, int) {}
void Display::won() {}
void Display::lost() {}

struct Sprite { int art, frame, x, y; };

// The fields of the game's microgame screen object that its sound methods
// use (see ConstructSceneRecordWidget): sound enabled at 0x1184, the game
// data at 4, sound handles at 0x1098-0x10d7, jingle sequences at 0x1180.
static u8 scene[0x1200];
static void initScene(u8 *game) {
    memset(scene, 0, sizeof scene);
    *(u8 **)(scene + 4) = game;
    *(short *)(scene + 0x1180) = 0xbc;
    *(short *)(scene + 0x1182) = 0xbd;
    scene[0x1184] = 1;
}

struct HostDisplay : Display {
    Sprite sprites[15];
    int mouseDown = 0, mouseX = -1, mouseY = -1;
    int result = 0;  // 1 won, -1 lost
    int finished = 0;
    HostDisplay() { for (auto &s : sprites) s.art = -1; }
    void drawObject(int object, int art, int frame, int x, int y, int) override {
        if (object >= 0 && object < 15) sprites[object] = {art, frame, x, y};
    }
    int touched() override { return mouseDown; }
    int touchX() override { return mouseX; }
    int touchY() override { return mouseY; }
    void update(int step, int tempo, int mirror) override { target_02033c84(scene, step, tempo, mirror); }
    void timeout() override { finished = 1; target_02033ed4(scene); }
    void playSound(int sound, int x) override { target_02033f14(scene, sound, x); }
    void won() override { result = 1; target_0203411c(scene); }
    void lost() override { result = -1; target_02034144(scene); }
};

static unsigned lz11(const u8 *src, size_t n, std::vector<u8> &out) {
    size_t size = src[1] | src[2] << 8 | src[3] << 16, i = 4;
    if (!size) { size = src[4] | src[5] << 8 | src[6] << 16 | (size_t)src[7] << 24; i = 8; }
    while (out.size() < size + 0x100 && i < n) {
        u8 flags = src[i++];
        for (int b = 0; b < 8 && out.size() < size + 0x100 && i < n; ++b) {
            if (!(flags & (0x80 >> b))) { out.push_back(src[i++]); continue; }
            size_t len, disp; int a = src[i] >> 4;
            if (a == 0) { len = ((src[i] & 15) << 4 | src[i + 1] >> 4) + 0x11; disp = ((src[i + 1] & 15) << 8 | src[i + 2]) + 1; i += 3; }
            else if (a == 1) { len = ((src[i] & 15) << 12 | src[i + 1] << 4 | src[i + 2] >> 4) + 0x111; disp = ((src[i + 2] & 15) << 8 | src[i + 3]) + 1; i += 4; }
            else { len = a + 1; disp = ((src[i] & 15) << 8 | src[i + 1]) + 1; i += 2; }
            while (len--) out.push_back(out[out.size() - disp]);
        }
    }
    return (unsigned)out.size();
}

// A ROM .GP file is the 0x100-byte header followed by the rest LZ11-packed.
static bool loadGame(const char *path, std::vector<u8> &game) {
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    std::vector<u8> raw;
    int c;
    while ((c = fgetc(f)) != EOF) raw.push_back((u8)c);
    fclose(f);
    if (raw.size() >= 0x10000) { game.assign(raw.begin(), raw.begin() + 0x10000); return true; }
    if (raw.size() < 0x104 || raw[0x100] != 0x11) return false;
    game.assign(raw.begin(), raw.begin() + 0x100);
    lz11(&raw[0x100], raw.size() - 0x100, game);
    game.resize(0x10000);
    return true;
}

static unsigned rgb(unsigned short c) {
    unsigned r = (c & 31) * 255 / 31, g = (c >> 5 & 31) * 255 / 31, b = (c >> 10 & 31) * 255 / 31;
    return r << 16 | g << 8 | b;
}

// 4bpp 8x8 tiles in row-major order, `tilesWide` tiles per row.
static int tiledPixel(const u8 *tiles, int tilesWide, int x, int y) {
    const u8 *t = tiles + 32 * ((y / 8) * tilesWide + x / 8);
    u8 b = t[(y % 8) * 4 + (x % 8) / 2];
    return (x & 1) ? b >> 4 : b & 15;
}

struct Player {
    std::vector<u8> game;
    MicrogameRuntime *rt = nullptr;
    HostDisplay display;
    unsigned frame[PLAY_W * PLAY_H];

    void start(unsigned seed) {
        if (!rt) rt = (MicrogameRuntime *)calloc(1, sizeof(MicrogameRuntime) + 0x100);
        memset(rt, 0, sizeof(MicrogameRuntime));
        target_020346c0(rt->clock);
        rt->tempo = 0x78;  // as ConstructMicrogameRuntime
        rt->beat = rt->firstBeat = -1;
        rt->game = game.data();
        initScene(game.data());
        display = HostDisplay();
        rt->display = &display;
        target_01ff9ccc(rt, seed);
        target_01ff9e48(rt);
    }

    // One 60 Hz frame: the engine, then the sound library's frame work
    // (NNS_SndMain), then that frame's audio.
    void step() {
        if (!display.finished) target_01ffae8c(rt);
        snd_host_frame();
        snd_host_output();
    }

    void render() {
        u8 *g = game.data();
        for (int y = 0; y < PLAY_H; ++y)
            for (int x = 0; x < PLAY_W; ++x) {
                int v = tiledPixel(g + 0x100, PLAY_W / 8, x, y);
                frame[y * PLAY_W + x] = rgb(wwdiy_palette_bg[v ? v : 14]);
            }
        // Draw back to front: the first object in draw order is on top.
        int count = target_020313b4(g);
        for (int k = count - 1; k >= 0; --k) {
            int obj = target_02031618(g, k);
            if (obj < 0) continue;
            Sprite &s = display.sprites[obj];
            if (s.art < 0) continue;
            u8 *tiles = target_020314c0(g, obj, s.art, s.frame);
            if (!tiles) continue;
            int size = (target_02030fec(g, obj) + 1) * 16;
            int left = s.x - size / 2, top = s.y - size / 2;
            for (int y = 0; y < size; ++y)
                for (int x = 0; x < size; ++x) {
                    int px = left + x, py = top + y;
                    if (px < 0 || py < 0 || px >= PLAY_W || py >= PLAY_H) continue;
                    int v = tiledPixel(tiles, size / 8, x, y);
                    if (v) frame[py * PLAY_W + px] = rgb(wwdiy_palette_obj[v]);
                }
        }
    }
};

static Player player;
static unsigned seed = 1;

static void writeBmp(const char *path) {
    FILE *f = fopen(path, "wb");
    if (!f) return;
    BITMAPFILEHEADER fh = {};
    BITMAPINFOHEADER ih = {};
    ih.biSize = sizeof ih; ih.biWidth = PLAY_W; ih.biHeight = -PLAY_H; ih.biPlanes = 1; ih.biBitCount = 32;
    fh.bfType = 0x4d42; fh.bfOffBits = sizeof fh + sizeof ih; fh.bfSize = fh.bfOffBits + sizeof player.frame;
    fwrite(&fh, sizeof fh, 1, f); fwrite(&ih, sizeof ih, 1, f); fwrite(player.frame, sizeof player.frame, 1, f);
    fclose(f);
}

static void title(HWND w) {
    char t[128];
    const char *state = player.display.result > 0 ? "WON!" : player.display.result < 0 ? "lost" : "playing";
    if (player.display.finished) state = player.display.result > 0 ? "WON! (R to retry)" : "lost (R to retry)";
    snprintf(t, sizeof t, "WarioWare D.I.Y. native player - %s - beat %d", state, player.rt->beat);
    SetWindowTextA(w, t);
}

static LRESULT CALLBACK wndProc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    HostDisplay &d = player.display;
    switch (m) {
    case WM_LBUTTONDOWN: SetCapture(w); d.mouseDown = 1; // fall through
    case WM_MOUSEMOVE:
        d.mouseX = (short)LOWORD(lp) / SCALE; d.mouseY = (short)HIWORD(lp) / SCALE; return 0;
    case WM_LBUTTONUP: ReleaseCapture(); d.mouseDown = 0; return 0;
    case WM_KEYDOWN:
        if (wp == 'R') player.start(++seed);
        if (wp == VK_ESCAPE) PostQuitMessage(0);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC dc = BeginPaint(w, &ps);
        BITMAPINFO bi = {};
        bi.bmiHeader.biSize = sizeof bi.bmiHeader; bi.bmiHeader.biWidth = PLAY_W; bi.bmiHeader.biHeight = -PLAY_H;
        bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
        StretchDIBits(dc, 0, 0, PLAY_W * SCALE, PLAY_H * SCALE, 0, 0, PLAY_W, PLAY_H, player.frame, &bi, DIB_RGB_COLORS, SRCCOPY);
        EndPaint(w, &ps);
        return 0;
    }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(w, m, wp, lp);
}

int main(int argc, char **argv) {
    if (argc < 2 || !loadGame(argv[1], player.game)) {
        fprintf(stderr, "usage: %s <microgame.GP|game.bin> [--frames N --dump out.bmp]\n", argv[0]);
        return 1;
    }
    int frames = -1;
    const char *dump = nullptr, *wav = nullptr, *sdat = nullptr;
    for (int i = 2; i + 1 < argc; ++i) {
        if (!strcmp(argv[i], "--frames")) frames = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--wav")) wav = argv[++i];
        else if (!strcmp(argv[i], "--sdat")) sdat = argv[++i];
        else if (!strcmp(argv[i], "--dump")) dump = argv[++i];
        else if (!strcmp(argv[i], "--seed")) seed = atoi(argv[++i]);
    }
    // Sound: the ROM's sound archive, by default from the extracted ROM.
    char path[MAX_PATH];
    if (!sdat) {
        GetModuleFileNameA(0, path, MAX_PATH);
        char *slash = strrchr(path, '\\');
        strcpy(slash ? slash + 1 : path, "..\\..\\extract\\usa\\files\\Sound\\DSMIO_NTR_Sound_US.sdat");
        sdat = path;
    }
    target_0219f010[0xd0] = 1;  // sound enabled
    bool sound = snd_host_init(sdat, frames >= 0 ? wav : nullptr);
    if (!sound) fputs("no sound (sound archive or snd7.dll not found)\n", stderr);
    player.start(seed);
    if (frames >= 0) {  // headless run for testing
        // WWDIY_TAPS=n: tap a random point for a few frames every n frames.
        int taps = getenv("WWDIY_TAPS") ? atoi(getenv("WWDIY_TAPS")) : 0;
        unsigned r = seed * 2654435761u;
        for (int i = 0; i < frames; ++i) {
            if (taps) {
                if (i % taps == 0) {
                    r = r * 1103515245u + 12345u; player.display.mouseX = (r >> 8) % PLAY_W;
                    r = r * 1103515245u + 12345u; player.display.mouseY = (r >> 8) % PLAY_H;
                }
                player.display.mouseDown = i % taps < 3;
            }
            player.step();
        }
        snd_host_close();
        player.render();
        if (dump) writeBmp(dump);
        printf("frames %d beat %d won %d lost %d finished %d\n", frames, player.rt->beat, player.rt->won,
               player.rt->lost, player.display.finished);
        if (getenv("WWDIY_DEBUG"))
            for (int i = 0; i < 15; ++i) {
                MicrogameObject &o = player.rt->objects[i];
                Sprite &s = player.display.sprites[i];
                printf("obj %d exists %d start %d active %d pos %d,%d art %d frame %d sprite %d at %d,%d\n", i,
                       target_02030964(player.game.data(), i), target_02030a34(player.game.data(), i, 0), o.active,
                       o.x >> 12, o.y >> 12, o.art, o.frame, s.art, s.x, s.y);
                for (int a = 0; a < 2; ++a) {
                    RuleAction &r = player.rt->actions[i][0][a];
                    printf("   start action %d: kind %d mode %d args", a, r.kind, r.mode);
                    for (int k = 0; k < 10; ++k) printf(" %d", r.args[k]);
                    printf("\n");
                }
            }
        return 0;
    }
    WNDCLASSA wc = {};
    wc.lpfnWndProc = wndProc; wc.hInstance = GetModuleHandleA(0); wc.lpszClassName = "wwdiy";
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    RegisterClassA(&wc);
    RECT r = {0, 0, PLAY_W * SCALE, PLAY_H * SCALE};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME, FALSE);
    HWND w = CreateWindowA("wwdiy", "WarioWare D.I.Y.", (WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME) | WS_VISIBLE,
                           CW_USEDEFAULT, CW_USEDEFAULT, r.right - r.left, r.bottom - r.top, 0, 0, wc.hInstance, 0);
    timeBeginPeriod(1);
    LARGE_INTEGER freq, last, now;
    QueryPerformanceFrequency(&freq); QueryPerformanceCounter(&last);
    double carry = 0;
    for (;;) {
        MSG msg;
        while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return 0;
            TranslateMessage(&msg); DispatchMessageA(&msg);
        }
        QueryPerformanceCounter(&now);
        carry += (double)(now.QuadPart - last.QuadPart) / freq.QuadPart * 60.0;
        last = now;
        if (carry > 4) carry = 4;
        if (sound) carry = 1;  // audio output paces the game (it blocks when ahead)
        while (carry >= 1) { player.step(); carry -= 1; }
        player.render();
        title(w);
        InvalidateRect(w, 0, FALSE);
        Sleep(1);
    }
}
