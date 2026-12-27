# ctrQuake in stereo 3D (New 3DS)

Quake for the New Nintendo 3DS with the GPU renderer, the 3D slider, Circle Pad and C-stick
controls and Ogg music. A work in progress; no game data is included.

## Download and install

Get `ctrQuake.3dsx` from the [Releases page](https://github.com/KClough/ctrQuake/releases).
Put it in `/3ds/ctrQuake/` on the SD card, with your own Quake data in `/3ds/ctrQuake/id1/`
(`pak0.pak`, `pak1.pak`, optional `music/trackNN.ogg`), and `/3ds/dspfirm.cdc` for sound.
Start it from the Homebrew Launcher.

To have it on the HOME menu instead, install `ctrQuake.cia` with FBI. Builds from every push are
under [Actions](https://github.com/KClough/ctrQuake/actions); the first release (v0.1.0) has only
the `.3dsx`. Both use the same data folder. Only tested on a New 3DS. The release notes have the
details.

## Build

With devkitARM, libctru and `3ds-libvorbisidec` (dkp-pacman), CI uses the Docker image
`devkitpro/devkitarm:20260610`:

    git submodule update --init
    make -C picaGL
    make

Output: `ctrQuake.3dsx`. picaGL is a submodule (KClough/picaGL, branch `ctrquake-n3ds`,
with stereo targets); `PICAGL=<path>` uses another checkout.

`cia/build.sh` then makes `ctrQuake.cia` (needs `makerom` from
[Project_CTR](https://github.com/3DSGuy/Project_CTR)). Its banner (`cia/banner.bnr`) and icon use
the Quad Damage model and the rune pickup sound from Quake, by id Software; they are not covered
by the GPL.

`make BUILD=build-test TARGET=ctrQuake-gpu-test STEREO_TEST_TOOLS=1` is a test build that saves
both eyes as BMPs every 4 seconds when `sdmc:/3ds/ctrQuake/shots/` exists.

## How the stereo works

- **Eyes** (`view.c` `V_RenderStereo`): the view is moved sideways by ±half the eye distance
  and rendered into picaGL's left, then right color buffer. The projection is off-axis
  (`gl_rmain.c` `R_StereoFrustum`), so the eyes converge 96 units ahead with no toe-in.
- **Weapon** (`R_DrawViewModel`): moves with the eye and is drawn with a modelview shear, so
  it is one solid gun just in front of the screen instead of two.
- **HUD, menus, console, crosshair** (`gl_screen.c`): drawn once per eye, `r_stereo_hud` px
  (default 10) in front.
- **Strength**: slider × `r_stereo_depth` / 5 (default 3, 0 = off). With the slider at 0 it
  renders once, flat.
- `gl_ztrick` defaults to 0: with it on, picaGL drops the gun every other frame.

The 3DS port is masterfeizz's [ctrQuake](https://github.com/masterfeizz/ctrQuake). Licence:
GPL, see `COPYING`.
