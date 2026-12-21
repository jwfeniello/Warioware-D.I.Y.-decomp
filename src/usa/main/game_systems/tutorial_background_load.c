#include "wwdiy/microgame_engine.h"

int *CopyTutorialCommand(int *to, const int *from);
void WritePackedTileRegion(CanvasSurface *canvas, const u8 *pixels);
void LoadTutorialFile(TutorialScript *script);

/* Copies the background of the display's game into its canvas. */
void LoadMicrogameDisplayBackground(MicrogameDisplay *display)
{
    u8 *game = display->game;

    if (game != 0) {
        WritePackedTileRegion(&display->background, game + GAME_BACKGROUND);
    }
}

/* Returns from a tutorial file called by another (CallTutorialFile): loads the
 * calling file again and goes on where it was. */
void ReturnFromTutorialFile(TutorialScript *script)
{
    int depth = script->depth;

    if (depth > 0) {
        --depth;
        script->depth = depth;
        script->file = script->callStack[depth][0];
        script->index = script->callStack[script->depth][1];
        LoadTutorialFile(script);
        CopyTutorialCommand((int *)&script->current, (const int *)&script->commands[script->index]);
    }
}
