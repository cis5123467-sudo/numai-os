# N0120 installer packaging

Build the matching Slot B userland as described in the repository README. Use a Salty-OS Launcher v4.7 checkout with `launcher.patch` applied.

For **26.4.0**, build the base with the default settings.

```sh
gmake PLATFORM=device build
```

For **24.8.0**, use separate object and output directories.

```sh
gmake PLATFORM=device BUILD_DIR=output/epsilon24 BUILD_DIR_DEVICE=output/epsilon24/device \
  NUMAI_LAUNCHER_FLAGS='-DEXPECTED_VERSION=\"24.8.0\" -DUSERLAND_LIMIT=0x90570000u' build
```

Pass the matching base app from `output/device/app.nwa` or `output/epsilon24/device/app.nwa` to `scripts/patch_dfu.py` with its userland, model **120** and a version-specific output filename.

The firmware change on 24.8.0 is based on NumWorks' upstream version-24 branch. The separate installer patch is based on SaltyMold's GPL-3.0 launcher. Keep the upstream notices with their respective source.
