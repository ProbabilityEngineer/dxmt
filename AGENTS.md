AI must not be used to generate code for contributions to this project.

Private derivative exception: AI-generated code is permitted for the owner's
private derivative on any branch, locally and on the owner's fork (`origin`,
`ProbabilityEngineer/dxmt`). This exception does not apply to upstream
contributions: upstream has a no-AI policy, so AI-generated work must never be
pushed, proposed or otherwise submitted upstream (see below). AI-generated
changes must remain separate from upstream contribution work.

This work is a private derivative. Do not submit it upstream.

## No upstream publication — all branches

Never push any branch, tag, commit, or other ref to the upstream DXMT
repository (`3Shain/dxmt`), whether through the `upstream` remote, a direct
URL, another remote alias, or an API. Do not open upstream pull requests or
otherwise publish this private derivative upstream.

This prohibition applies on every branch and in every worktree, not just
`private/elite-metalfx4`. Permission to commit locally or push to the owner's
fork does not authorize upstream publication. Keep this policy when creating
or updating branches; do not remove it to bypass the restriction.

## The elite-mac branch: where the changes are

`elite-mac` is DXMT `main` plus fixes for Elite Dangerous under CrossOver,
built for ED Unofficial Patch for Mac (`~/git/ports/ED-UP-Mac`). That
project's `docs/introduction.md` has the contract between the two: each
private feature, and what ED-UP does on stock DXMT. List the fork's own
commits with `git log upstream/main..elite-mac`.

- **The contract with ED-UP** is `src/d3d11/d3d11_interfaces.hpp`:
  - private features answered by `CheckFeatureSupport`
    (`MTL_FEATURE_PRIVATE_*`, numbers `0x4544xxxx`), in
    `d3d11_context_impl.cpp`;
  - private swapchain data (`DXMT_PRIVATE_DATA_*` GUIDs), read in
    `d3d11_swapchain.cpp`.
  
  ED-UP keeps its own copy in `src/d3d11/metal_fx_engine.h`: change both
  together, and add a feature for every fix ED-UP works around.
- **Write masks with discard:** the shader converter, `src/airconv/`
  (`dxbc_converter.cpp`, `dxbc_io_helper.cpp`), plus the pipeline key in
  `src/d3d11/d3d11_pipeline*.{hpp,cpp}`.
- **Indexed stream output:** `src/airconv/dxbc_converter.cpp`,
  `src/airconv/nt/dxbc_io_helper.cpp`, `src/dxmt/dxmt_context.*`,
  `d3d11_context_impl.cpp`.
- **Any change to the converter's output must move `AIRCONV_VERSION`**
  (`src/airconv/airconv_public.h`; the fork's values are `0x4544xxxx`). The
  on-disk shader cache is keyed by it alone, so a game with an old cache
  keeps the old shaders otherwise.
- **MetalFX scalers:** freeing idle ones is in `d3d11_context_impl.cpp`.
- **HDR presentation:**
  - `src/dxmt/dxmt_command.metal` (`fs_present_quad`): PQ to nits, BT.2408
    EETF, EDR headroom, back to PQ;
  - `src/dxmt/dxmt_presenter.*`: the layer's colour space and EDR flag, set
    when the present pipeline is rebuilt;
  - `src/d3d11/d3d11_swapchain.cpp`: metadata and the reference white.
- **VRR and the present log:** `dxmt_presenter.*`, `d3d11_swapchain.cpp`,
  and `src/winemetal/unix/winemetal_unix.c` (`DXMT_PRESENT_LOG`).
- **winemetal Unix calls are numbered by position.** A new call goes at the
  end of **both** tables in `src/winemetal/unix/winemetal_unix.c` (64-bit and
  wow64), and its thunk in `winemetal_thunks.c` uses that number.

**Building.** There are two builds, both from a clean commit (`strip=true`
installs the stripped files that releases ship). Copy the options from an
existing `build/*/meson-logs/meson-log.txt`.

- **arm64ec** (Apple silicon):
  - cross file `build-arm64ec.txt`;
  - LLVM `toolchains/llvm-darwin-arm64`;
  - Wine `~/Library/Developer/Toolchains/wine-prefix/usr/local`;
  - compilers from `~/Library/Developer/Toolchains/llvm-mingw/bin` on `PATH`.
- **x64:**
  - cross file `build-win64.txt`;
  - LLVM `toolchains/llvm-darwin`;
  - Wine `toolchains/wine`.

Both builds take `-Dbuildtype=release -Denable_nvapi=true
-Denable_nvngx=true -Denable_d3d12=true -Dstrip=true` and
`-Dprefix=build/<name>-install-<arch>`, then `meson install`. CrossOver
Preview's `lib/dxmt` takes the install trees' `aarch64-*` and `x86_64-*`
folders. Leave out `d3d12.dll` and `*.dll.a`.

## Entire

Entire is enabled. Keep session/checkpoint uploads disabled unless the owner
explicitly authorizes them. Ask before changing Entire configuration or
performing destructive operations. When using Entire commands, consult
`entire agent-help` for current usage.

# Scope, verification, and cost boundaries

Treat the requested outcome as the scope boundary. Complete the work without
asking permission for each ordinary implementation or verification step.

## Included by default

When I authorize implementation, you may:
- Inspect relevant code, documentation, configuration, and local evidence.
- Make the changes necessary for the requested outcome.
- Add or update focused regression tests for the changed behavior.
- Run relevant local tests, type checks, linters, and incremental builds
  using existing local dependencies and toolchains.
- Reproduce a reported failure and verify that the change addresses it.

These permissions do not authorize unrelated refactoring, cleanup, new
features, or broad test-suite expansion.

## Keep verification proportional

Use the smallest set of checks that directly establishes the requested
behavior and guards likely regressions. Prefer existing test infrastructure.

A focused regression test and a relevant build/check are normally enough.
Do not recursively add tests for test helpers, validators for validators,
or additional planning and review layers merely to increase confidence.

If a check exposes a defect in the requested change, fix it and rerun the
relevant check. If it exposes an unrelated problem, report it rather than
expanding scope.

Stop when the requested work is complete and the relevant checks pass.
If checks cannot run, report the specific blocker and remaining uncertainty;
do not invent substitute validation layers or claim success.

## Ask before expanding

Obtain approval before:
- Paid compute, remote CI, or other externally metered operations.
- Downloading or installing dependencies, or changing system/toolchain settings.
- Installing or deploying artifacts into applications, games, or live environments.
- Committing, pushing, publication, or destructive operations.
- Substantial unrelated work or unusually expensive local validation.

Before an operation that will trigger remote CI or publication, disclose the
expected downstream actions and obtain approval covering them. Approval for
the initiating operation alone does not authorize undisclosed downstream work.

Ordinary local tests and incremental builds are preauthorized; they do not
require a separate cost-approval exchange.

If project rules require verification substantially beyond these boundaries,
explain the conflict once and ask a concrete question. Do not repeatedly ask
for permission already granted.

## Reporting

Briefly report what changed, which checks ran and their results, and any
remaining limitations. Distinguish verified behavior from hypotheses.
Do not create extra plans, reports, manifests, or evidence archives unless
requested or necessary for the task.

This restriction concerns extra process documentation, not artifacts required
to implement or operate the requested behavior, such as lossless spill files,
generated assets, or normal build and test output.
