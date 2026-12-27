Quake with stereoscopic 3D for the New Nintendo 3DS, using the GPU renderer: a work in progress, not played from start to finish. **No game data is included.**

You need a New 3DS, New 3DS XL or New 2DS XL with custom firmware and the Homebrew Launcher, `/3ds/dspfirm.cdc` for sound (dumped with DSP1), and the data files from your own copy of Quake. The original 3DS has not been tested.

There are two versions of the same game; pick one:

- `ctrQuake.cia` puts Quake on the HOME menu: install it with FBI
- `ctrQuake.3dsx` starts from the Homebrew Launcher: copy it to `/3ds/ctrQuake/ctrQuake.3dsx`

Both need these on the SD card:

- `/3ds/ctrQuake/id1/pak0.pak` and `/3ds/ctrQuake/id1/pak1.pak` (the full game; `pak0.pak` alone is the shareware episode)
- optional music: `/3ds/ctrQuake/id1/music/track02.ogg` … `track11.ogg`

The game data always comes from `/3ds/ctrQuake/`.

What's in it:

- 3D with the 3D slider: one solid gun just in front of the screen, the HUD and menus slightly in front of the gun. Strength is the slider times `r_stereo_depth` (default 3, 0 = off); HUD depth is `r_stereo_hud` (default 10)
- Circle Pad to move, C-stick and touch screen to look
- Music from Ogg files, volume set by CD Music Volume in the options

Tested so far: an earlier build of the 3D and the Circle Pad and C-stick controls was played on a New 3DS. The music and the HUD depth have only been checked in the Azahar emulator.

The 3DS port is masterfeizz's [ctrQuake](https://github.com/masterfeizz/ctrQuake) (`hardware-rendering` branch), drawn with [picaGL](https://github.com/masterfeizz/picaGL); the stereo support in picaGL is on [KClough/picaGL](https://github.com/KClough/picaGL/tree/ctrquake-n3ds). Quake is by id Software, released under the GPL.
