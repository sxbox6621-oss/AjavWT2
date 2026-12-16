# AjavWT2

**Original wavetable synthesizer for Akai MPC Live III (standalone VST2)**

AjavWT2 is a touchscreen-first instrument focused on modern hip-hop, Southern trap, melodic bells, keyboards, plucks, choir textures, leads and 808/sub bass. It uses its own synthesis engine, visual design and factory sounds. No Serum artwork, presets, wavetables or code are used.

![AjavWT2 MAIN touch page](docs/screenshots/TUI-1-MAIN.png)

## Download v1.0.0 — development build

- Build the installation archive from the pinned SDK using [the reproducible build instructions](docs/ENGINEERING.md), or obtain it from the [GitHub Actions build artifacts](https://github.com/sxbox6621-oss/AjavWT2/actions) if available. The locally compiled ZIP and 13 rendered audio examples have been delivered separately to the project owner.
- [SHA-256 checksums of the locally delivered ZIPs](dist/SHA256SUMS).
- [Engineering and build instructions](docs/ENGINEERING.md) · [Validation reports](docs/validation/) · [All touchscreen previews](docs/screenshots/)

**Status:** cross-compiled with the official MPC Plugin Builder SDK; desktop host and file validation passed. Physical MPC Live III testing is still outstanding. This is an experimental development build, not evidence of feature parity or sonic superiority over commercial instruments.

## Standalone installation

1. Check that your MPC Live III is running MPC OS 3.10.1 or later.
2. Unzip the MPC download. Copy the **entire** `Ajav - VST - AjavWT2` folder into `VST2 Plugins` at the root of a USB drive (or internal drive).
3. On the MPC, open **Preferences → Enhancements (Beta)**. Enable **Enable Enhancements** and **External Plugin Support**, and read the warning.
4. Create an instrument plugin program and open **External Plugins → AjavWT2**.
5. Test in a new project first, starting with a single instance, and back up your project. This is experimental plugin support without host crash isolation.

The Live III uses the ARM64 library. The ARM32 sibling is included for other supported standalone MPC hardware. MPC Sample supports effects only and cannot load this instrument. The ZIP is not a Windows/macOS DAW binary.

## Sound engine

- Three morphing wavetable oscillators with 32 original tables, 16 frames per table, band-limited mip levels and interpolated lookup.
- Up to 16-note polyphony and five unison lanes per oscillator; independent tuning, level, pan, detune and warp.
- Phase bend, phase modulation, sync-style warp and saturation; separate sub and noise.
- Two multimode state-variable filters with drive, resonance, key tracking and modulation.
- Two ADSR envelopes, two five-shape LFOs, selectable modulation targets, tempo sync and four performance macros.
- Mono legato glide, pitch bend and pitch-drop transient controls for 808s.
- Stereo chorus, echo, reverb, width, distortion and compression.
- 77 editable parameters and five read-only DSP telemetry values.

## Factory sounds: 1,280 MPC presets

The bank uses 40 original sound-design recipes, eight distinct voicings and four production treatments. Each patch has its own native state file and has been rendered in the automated audit. The library is algorithmically expanded, not 1,280 hand-auditioned recordings.

| Category | Presets | Character |
|---|---:|---|
| Keys | 192 | Glass keys, electric piano, organ, piano-like plucks |
| Bells | 128 | Metallic bells, crystalline and atmospheric tones |
| Mallets | 96 | Wood, glass and percussive textures |
| Plucks | 128 | Guitar-like, harp-like and synthetic plucks |
| Brass | 96 | Stabs, layered and analog-style brass |
| Strings | 96 | Bow-like and ensemble textures |
| Choir | 64 | Formant and vocal-like synthetic tones |
| Winds | 64 | Air and reed-like colors |
| Leads | 128 | Glide, melodic and wide leads |
| Pads | 96 | Slowly evolving atmospheric layers |
| 808 | 96 | Pitch-drop and sustained sub designs |
| Bass | 96 | Reese, rubbery and gritty bass |
| **Total** | **1,280** | |

## Touchscreen design and feedback

Eight editing views mapped onto six MPC function keys: MAIN/MOD, OSC A, OSC B, OSC C, FILTER/FX, ENV. Original graphics use actual oscillator table data. Wavetable waterfall and single-cycle plots display eight visual steps across the 16 DSP frames; live scan parameters follow effective modulation at 30 Hz and stereo peak values represent audio output. The screenshot below is a **software preview with illustrative parameter values**, not a hardware photograph.

![Modulated scan and peak meter preview](docs/screenshots/09-main-scan-telemetry-preview.png)

| View | Purpose |
|---|---|
| [MAIN](docs/screenshots/TUI-1-MAIN.png) | Oscillator overview and performance controls |
| [MOD](docs/screenshots/TUI-2-MOD.png) | LFO shapes, modulation and macros |
| [OSC A](docs/screenshots/TUI-3-OSC_A.png) | Oscillator A editing |
| [OSC B](docs/screenshots/TUI-4-OSC_B.png) | Oscillator B editing |
| [OSC C](docs/screenshots/TUI-5-OSC_C.png) | Oscillator C editing |
| [FILTER](docs/screenshots/TUI-6-FILTER.png) | Filter controls and nominal response |
| [FX/PLAY](docs/screenshots/TUI-7-FX_PLAY.png) | Effects, pitch and performance |
| [ENV](docs/screenshots/TUI-8-ENV.png) | Envelope and voice editing |

The visual plots are parameter-driven filmstrips, not live waveform or spectrum analyzers. Physical screen repaint and Q-Link behavior need an on-device test.

## Verification

| Check | Outcome |
|---|---|
| ARM64 and ARM32 cross-compile | Pass |
| MPC SDK folder validation | 0 errors, 0 warnings |
| VST2 host simulator | 19 passed, 0 warnings, 0 failures |
| All 1,280 factory presets | 1,280 successful renders, 1,280 distinct audio fingerprints |
| DSP-derived scan and stereo peaks | Pass |
| 16 notes × 3 oscillators × 5 unison lanes | 240 active lanes rendered on desktop |
| On-device performance and UI | Pending |

## Source layout

- `plugins/AjavWT2/src/`: oscillator, filter, voice, effects and VST2 implementation
- `plugins/AjavWT2/presets/presets.json` and `tools/make_presets.py`: original preset values and deterministic generator
- `plugins/AjavWT2/ui.json`, `tools/make_ui.py`: original skin layout and artwork generator
- `tools/`: asset and bank generators, function-key mapping
- `tests/`: preset, rendering and telemetry audits
- `docs/`: screenshots, test reports and engineering notes

Built with the [official MPC Plugin Builder SDK](https://github.com/inmusic-software/mpc-plugin-builder-sdk). SDK license included with the binary package. Akai and MPC are third-party trademarks; no affiliation or endorsement is claimed.
