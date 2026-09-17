# fdcx-hash

FDCX's proof-of-work hash. Vendored from Iron Fish's FishHash and modified here.

- Upstream: https://github.com/iron-fish/fish-hash
- License: MPL-2.0 (per the `fish_hash` crate); modifications to these files remain MPL-2.0.
- Bundles BLAKE3 and Keccak under `3rdParty/`.

Local changes: `3rdParty/blake3.c` guards the `blake3_neon.c` include behind `BLAKE3_USE_NEON` so it builds on non-ARM targets.
