# c_o_n_j_u_r: agent guide

The video player and shader engine of [r_e_c_u_r](https://github.com/wsjk/r_e_c_u_r): an openFrameworks 0.10.1 app in C++ for the
Raspberry Pi 3B. It has no UI. r_e_c_u_r starts it and controls it over OSC.

## Ground rules

1. **It builds only on the Pi** (or an image with the same openFrameworks and addons). GCC 6.3, so no C++17 library features.
2. **Keep video on the graphics chip.** With `ofxomxplayer` a frame is already a GPU texture. Reading it back to `ofPixels` costs more than everything
   else in a frame. Only detour and recording need pixels.
3. **Skip work for things not on screen**: `isPlayerVisible`, and no draw or shader pass for inactive layers.
4. **Put logic that needs no openFrameworks in its own header** and test it in `tests/`, as `clipTiming.h`, `playbackSpeed.h` and
   `frameStats.h` do. Run `make -C tests` before each commit; it works on any computer.
5. **Both backends must keep working**: `ofxomxplayer` (hardware, no reverse) and `ofvideoplayer` (CPU, can reverse).
6. `bin/c_o_n_j_u_r` in git is an old prebuilt binary. Don't commit a rebuilt one by accident.

## Where things are

| Area | Where |
| :--- | :--- |
| Setup, frame loop, layers, OSC commands | `src/ofApp.cpp`: `update`, `drawScreen`, `receiveMessages` |
| Player: load, play, speed, seek, end of clip | `src/videoPlayer.cpp`, on top of `recurVideoPlayer` |
| When a clip ends, where to seek | `src/clipTiming.h` |
| Allowed speeds per backend | `src/playbackSpeed.h` |
| Drawing heavy shaders smaller | `src/scaledShader.h`, `src/shaderScale.h`. The scale comes with `/shader/<0,1,2>/load` |
| Quarter size copy of the first picture, for shaders that declare `uniform sampler2D tex_small` | `src/scaledShader.h` |
| fps lines in the log | `src/frameStats.h` |
| `recurVideoPlayer`, `captur`, `detour`, `conjur` (shader) classes | the `ofxVideoArtTools` addon, **not in this repo** |

OSC: listens on 8000, answers on 9000 (`/player/<a,b,c>/status` and `/position`), always wrapped in a bundle. A new command goes in
`receiveMessages`, and its sender in r_e_c_u_r. Settings come from `bin/data/settings.xml`, which r_e_c_u_r rewrites.

## Known traps

- `ofxOMXPlayer` seeks to keyframes only, and freezes if asked for a point after the last one. `clipTiming::seekTarget` handles this.
- `ofxOMXPlayer` ignores a speed set before the clip is loaded or while it is paused, so `videoPlayer` applies it later (`speedPending`).
- With the hardware player the CPU idles and the Pi slows its graphics chip. Compare fps only with the `performance` CPU governor.
- The Pi camera preview was black in tests on old and new builds. Cause unknown.

## On the Pi

Use the `recur-hw-test` skill if it is installed: it builds, benchmarks, installs and rolls back over SSH. By hand: put the repo in
`openframeworks10.1/apps/myApps/c_o_n_j_u_r` and run `make Release`.

This is a fork of [cyberboy666/c_o_n_j_u_r](https://github.com/cyberboy666/c_o_n_j_u_r). Open pull requests against the fork, not upstream:
`gh pr create -R wsjk/c_o_n_j_u_r`.
