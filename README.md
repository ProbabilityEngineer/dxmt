# DXMT — elite-mac branch

> **This is the `elite-mac` branch of a personal fork, not the DXMT project.**
> It carries a few fixes for Elite Dangerous: Odyssey under CrossOver, built
> and released for [ED Unofficial Patch for Mac](https://github.com/ProbabilityEngineer/ED-Unofficial-Patch-Mac).
> The DXMT project does not support it: please do not report problems with
> this branch or its builds to DXMT.
>
> On top of DXMT `main` (as of the merge below the changes):
>
> - **Partial colour write masks** are emulated in pixel shaders that discard
>   (an Apple driver loses the discard otherwise; station window decals and
>   logos disappear).
> - **MetalFX temporal scalers** that have gone idle are freed when a new one
>   is made (stock DXMT keeps every scaler, so memory grows with each new
>   render size).
> - **HDR:** the game's HDR10 metadata (`SetHDRMetaData`) reaches the
>   present shader's tone mapping (stock DXMT drops it); black stays black;
>   and a reference white from the game keeps the tone curve's knee at or
>   above it, with a smooth roll-off above the knee.
> - **Stream output of indexed draws** writes one entry per index, in draw
>   order (stock DXMT writes each vertex at its index value). ED Unofficial
>   Patch for Mac uses it for held weapons' motion.
> - Each fix is **reported** as a private feature, so ED Unofficial Patch
>   for Mac can switch its own workaround off.
> - **Variable refresh rate (VRR):** with the game's VSync on, frames are
>   presented in step with the display, so an Adaptive-Sync or ProMotion
>   display varies its refresh rate with the frame rate (stock DXMT never
>   does). With VSync off, frames show at once, as in stock DXMT. VRR works
>   only inside the display's range (48-60 or 48-120 Hz on many external
>   monitors), with HDR on or off. Override in `dxmt.conf` with
>   `dxmt.displaySync = True` or `False` (default `Auto`).
> - **Present timing log** (diagnostic, off unless asked for): set
>   `DXMT_PRESENT_LOG` to a macOS file path in the bottle's environment, and
>   every 5 s a line gives the gaps between frames reaching the screen.
>
> Releases are tagged `elite-mac-vX.Y.Z`, matching the ED Unofficial Patch
> for Mac release (`macos-vX.Y.Z`) they were built for. Install instructions
> are in that project's README. DXMT is LGPL 2.1 or later (see `LICENSE`);
> this branch is its source.


A Metal-based translation layer for Direct3D 11 and 10 which allows running 3D applications on macOS using Wine.

For the current status of the project, please refer to the [project wiki](https://github.com/3Shain/dxmt/wiki).

The most recent development builds can be found [here](https://github.com/3Shain/dxmt/actions).


## Build

See [DEVELOPMENT.md](docs/DEVELOPMENT.md)
