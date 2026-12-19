# The stages (ov021-ov026)

While microgames are played, one of six overlays draws what both screens show
around them. Each is a subclass of the play scene of ov020
([microgame_engine.md](microgame_engine.md#the-play-scene-ov020)) that fills
its hooks (`MicrogamePlayScene` in
[microgame_play.h](../include/wwdiy/microgame_play.h)), so the functions are
named after them: `MonaStage_OnWon`, `AshleyStage_UpdateLevelUp`.

| Overlay | Class | Stage | Header | Graphics |
| --- | --- | --- | --- | --- |
| ov021 | `CGPMn` | Mona | [mona_stage.h](../include/wwdiy/mona_stage.h) | `Menu/GPMn` |
| ov022 | `CGPJm` | Jimmy T. | [jimmy_t_stage.h](../include/wwdiy/jimmy_t_stage.h) | `Menu/GPJm` |
| ov023 | `CGPAs` | Ashley | [ashley_stage.h](../include/wwdiy/ashley_stage.h) | `Menu/GPAs` |
| ov024 | `CGPOb` | Orbulon | [orbulon_stage.h](../include/wwdiy/orbulon_stage.h) | `Menu/GPOb` |
| ov025 | `CGPNv` | 9-Volt | [nine_volt_stage.h](../include/wwdiy/nine_volt_stage.h) | `Menu/GPNv` |
| ov026 | `CGPTv` | the TV stage: every other set | [tv_stage.h](../include/wwdiy/tv_stage.h) | `Menu/GPTv` |

The main engine draws the bottom (touch) screen and the sub engine the top
one; picture files end in B and T. BG0 is the microgame, BG1 and BG2 the
stage. Times below are ticks, 60 a second at the normal speed. The
descriptions come from the code and from drawing the graphics files; not
every phase was watched in the running game.

Three small headers hold what pairs of stages share:
[play_stage.h](../include/wwdiy/play_stage.h) (Mona, Jimmy T.),
[stage_scene.h](../include/wwdiy/stage_scene.h) (Ashley, Orbulon) and
[stage_sprite.h](../include/wwdiy/stage_sprite.h) (9-Volt, TV). They overlap,
but declare the sprites differently because the compiler needs it.

## Mona: "Mona: Temple Explorer!"

Mona and a cameraman go down a corridor of tiki faces. Top screen: ceiling with a sign (score) and a torch per life.
BG1 of both screens is a half transparent black layer with a round hole (torchlight; weight 6 of 16, 16 = black).
- Film (900 ticks, step ends 150, 330, 408, 660, 793, 818, 900): jungle from afar, logo spins in on top (affine BG3);
  the two search the undergrowth; "!"; the view moves up along the temple; they walk to the gate, fade to black; the
  corridor appears; the light opens. The session intro (retry) is the film from tick 660.
- Round start: 6 pictures in 30 ticks, a piece down the corridor; the next sign arrives and shows the score; the dark end
  grows. Command: the hole in the dark grows into the microgame (6 pictures bottom, 4 top). Result: backwards.
- Won: the tiki faces light up and laugh. Lost: the torch goes out, its stick falls from the top screen to the bottom one
  and bounces; 7 bats fly at the player; the corridor shakes; the light closes (stays closed on the last life).
- 1-Up: as won, a torch catches fire, banner "1-UP!". Boss / speed up: banner "BOSS STAGE" / "SPEED UP!".
- Game over: banner, dark; from 171 the temple outside with an angry face, the two walk out of the gate.
- Level up: logo; 118-358 "Home Treasure Shop Channel": Mona sells one of 8 golden products (Gold Bars $10,000 ... Gold
  Scroll, a toilet roll, $10,000,000), picked by chance with weights by level; a touch buys it ("Thank you!", "Sold Out").

## Jimmy T.: "Jimmy's Aerobics"

Jimmy from behind: legs on the bottom screen, blue afro and back on top; the lives are music notes on his back.
Every picture is one of 95 full-screen frames (enum JimmyTFrame); each phase plays a table {end tick, bottom, top}.
- Film (introDone, 900 ticks): grey close-ups "Are" (0-120) / man in a coat "You" (-240) / leg, coat hem, hand "Ready?"
  (-360); silhouette and spotlights scroll in (-420); lights flash, logo rises on the bottom screen (-660); then the
  session intro: the 4 notes appear one by one, he leans to both sides (also used alone on a retry, 240 ticks).
- Round start: two steps, then a lean left or right by turns; new score after tick 15. Command: 9-picture zoom in between
  his legs; the gap is colour-keyed green, the microgame shows through. Play: only the head bobs. Result: zoom out.
- Won: leg swing, 4 sparkles. Lost: lights out, he bends down, face upside down between his legs, shaking; notes squashed,
  then one flips away. 1-Up: bald for a moment, the afro lands on his head, "1-Up" slides by, the note comes back.
- Boss: reddish light, bounces. Speed up: runs on the spot. Game over: on his knees in the dark. Score screen: in the dark.
- Level up (480 ticks): dancing + logo; 118-358 a mobile phone ad ("Got Digits!" on top), every touch switches between the
  red "Funky!" and the white "Fit!" phone with a beep; dancing again.

## Ashley: "Magical Witch Ashley"

- Intro (1080 ticks): film leader counts 3-2-1; mansion and title on the moon, the picture pans to Ashley's face, she blinks; Ashley and Red on the forest path; both close up (head on the top screen, dress and Red below), she bows her head, Red speaks; the stage. Film scratches on BG1 throughout.
- Round: grey forest and moon. Ashley is a background (main BG1), Red a sprite. Top screen: 3-digit score and up to 4 spell books (lives). Command: the scene is on a TV, Ashley's silhouette grows until it fills the screens; result: backwards.
- Won: forest, moon and Ashley turn to colour; books flap; three shooting stars on the top screen (tick 31); Red dances (35).
- Lost: picture inverted; one book burns in a blue flame; by chance (1/3 each) nothing, a pumpkin head or a cat head on Ashley; Red hides behind her.
- 1-UP: caption rises through the bottom screen, a puff of pink smoke leaves a new book.
- Speed up: three white dogs run across, "SPEED UP" with three darker trailing copies. Boss: "BOSS STAGE", a ghost floats by on a sine wave.
- Level up (interactive): her name lights up, then "Ashley's Mask Boutique": each touch puts on the next mask (1, 3, 5 or 10 of 17, random; never a scary one first). Scary masks (angry pumpkin, skull, frog, monster, tiki) make Red cower behind his "SALE" sign. Last comes her own face (3 looks).
- Game over: it was a film set. The crew (ghosts with pumpkin heads: director, sound, camera) and the clapperboard "THE END" come in, Red and Ashley drop the pose. Next session: that scene goes dark, the close-up in colour, a wipe, then grey again as in the intro.

## Orbulon: live on Diamond News

- Intro (1080 ticks): logo slides in and out; a dog reporter with subtitles (message bank 0x38: "Here we go..." ... "3..." "2..." "1..." "Blastoff!"). On the top screen Orbulon's pig-shaped ship (probably the Oinker) flies in, lightning strikes it, he pops out and falls onto the rocket. His face close up, lift-off, flight.
- Round: rocket on the top screen, smoke column on the bottom one. The rocket's 4 stages are the lives; the score is the height ("LIVE ... 12m"). 10 poses per number of stages (enum OrbulonRocketPose). Command: the smoke parts; result: backwards.
- Won: two small yellow rockets overtake through both screens. Lost: the lowest stage breaks off in smoke and falls through both screens, Orbulon cries. 1-Up: a stage on a flame flies up and docks.
- Speed up: long flames. Boss: orange smoke, the rocket sways.
- Level up (interactive): ticker, then a news studio; a touch makes the professor point at the next picture, by level: "What...is that?" (Orbulon), "It appears...alien!" (heat image), "Scientists are baffled!" (footprint). The sky then changes blue -> red -> violet (OrbulonStage.sky).
- Game over: only the nose with Orbulon is left; it hangs, then falls.

## 9-Volt: "SUPER 9-VOLT"

An old platform game, "SUPER 9-VOLT": street on the bottom screen, sky and score on the top one.

- Intro (420 ticks): black, white from 10, a garbled picture for a moment after 60 (like a console with a bad contact), then the title board. The skateboard rolls in, 9-Volt runs after it and leaps on; "GAME START!!"; from 331 the street scrolls off. A retry starts at the title (240 ticks), the lives blink from x00 to x04.
- Round start: he pushes off, the street scrolls 384 pixels (ticks 11-45) to the next "?" block with the new score over it ("GO!!" in round 1); at 105 he jumps against the block. Command: zoom into the block (10 frames). Result: back out of it.
- Won: three jumps, a coin each, flying up to the top screen; yellow sky. Lost: a pit opens, he falls, his eyes last; purple sky; lives blink one down at 76.
- Life won: he eats a peach, "1UP", lives blink one up. Speed up: he eats something red and hot, flashes in colours. Boss: the sky turns red and stays red until the outro.
- Level up (480 ticks, files say "CM"): he rides out, fade to black, a castle (118-358) he rides into. Touching the screen there raises his flag and sets off four fireworks, five bursts each, in random order. Then back to the street.
- Game over: "GAME OVER" passes. Score screen: the street scrolls (61-240) back to the title board with the best score after "TOP-".

## The TV stage

Bottom (main) screen: a television with two speakers, Wario's zigzag moustache at its foot and, on the shop's stages, a plate with the series; its picture is Wario's face in white lines. Top (sub) screen: the top of the set with Wario's W, a box holding the score, and a strip with a dial per life.

| Style | Set | Look | When (TvStage_SetUp) |
| --- | --- | --- | --- |
| 0 | `GPSh` | dark red, robot head | any other mode: single games, scripts, samples |
| 1 | `GPGt` | blue, "2!" badge, robot head | PLAY_MODE_THREE: test play (game maker, job editor) |
| 2 | `GPMx` | light blue, glass bowl | shuffle stages (gPlaySet 0-5, 9-14, 18) |
| 3 | `GPHd` | orange, glass bowl | ultra hard (6, 15, 19) |
| 4 | `GPMr` | green, slot machine (always 3 digits) | mirror (20; also 7, 16, which have no shop text) |
| 5 | `GPSg` | yellow; only GPSgB exists, no sprites | gPlaySet 8, 17, 21: no shop text, left over |

Plate and music by gPlaySet: 0-8 "Diamond Software" (SEQ_M_TV2_*), 9-17 "D.I.Y. 1".."5"/"All" (TV1), 18-21 "Mix All" (TV3); other modes no plate, TV1. Shop themes (gSaveStageThemes) do not reach ov026: a theme 1-4 gives a round rule 0, 2, 3, 4 and so scene mode 20, 22, 23, 24 (Mona, Ashley, Orbulon, 9-Volt); without a theme the D.I.Y. stage is played here.

- Intro (shop stages only, 240 ticks): the TV switches on (burst, line, static, face); from 120 the set idles and the plate appears. On a retry the set first droops, rises at 35, a dial appears every 10 ticks.
- Round start: static for 20 ticks, then the face; dials turn, set bounces at the tempo. Command: zoom into the picture (7 frames bottom, 9 top), the microgame shows through the growing hole. Result: the same zoom backwards in 10 ticks.
- Won: Wario grins, everything cheers. Lost: crosses for eyes, the set droops, a dial vanishes. Life won: a dial appears, "1UP". Speed up / boss: static, dark, message slides through in 24 ticks each way.
- Game over: beaten face 30 ticks, TV switches off, "GAME OVER" at 60 stays. Score screen: `*Gameover*` pictures, all switched off.
- Samples (PLAY_MODE_SLOT_8) show "Sample" for the score. PLAY_MODE_7 shows antenna bars top right (*probably* the wireless link).

## Oddities of the original

- Mona's level-up shop picks a product with weights by level, but reads past
  its 9 rows from the tenth level up: it then always offers "Gold Statue 3"
  (`MonaStage_UpdateLevelUp`).
- `OrbulonStage_OnWonLife` seems to pick the rocket stage one off (read from
  the code, not watched).
