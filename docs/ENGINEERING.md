# Engineering notes

## Architecture
MIDI → voice allocation and portamento → three interpolated morphing oscillators (up to five lanes each) + sub/noise → two per-voice filters → envelopes and stereo voice mix → distortion, chorus, delay, reverb, width, compression and master output conditioning. The waveform bank is generated once during construction, rather than allocating on the audio path. See the source for precise processing order and formulas.

The UI uses the MPC host's documented touch-skin API rather than a native plugin-owned application window. Each bank of graphics is generated directly from the same wavetable C++ source used by the instrument. DSP telemetry publishes effective wavetable scan and stereo audio peaks at approximately 30 Hz. It is intentionally non-automatable. Filmstrips are discrete; the audio itself interpolates between the underlying frames. Filter plots represent nominal type/cutoff response, not a measurement of driven or resonant output. Envelope display is an attack illustration, not a complete time trace; LFO plots depict selected shape.

## Reproduce the build (Linux, Python 3.10+, g++)
The build uses SDK commit `0e1866d2bb7d7527b4a1bde532aa754516bd0544` and Zig 0.17.1. No private firmware or copied commercial synth assets required.

```sh
python3 -m pip install pillow ziglang==0.17.1
git clone https://github.com/inmusic-software/mpc-plugin-builder-sdk.git sdk
git -C sdk checkout 0e1866d2bb7d7527b4a1bde532aa754516bd0544
bash tools/build-and-test.sh
```

Generated outputs: `plugins/AjavWT2/build/`, `dist/ajavwt2-1.0.0-mpc.zip`, `dist/ajavwt2-1.0.0-audio-demos.zip`. The workflow runs the same script. The initial SDK UI generation has eight tabs; a post-processing step maps MOD and FX to the alternate sub-tabs of function keys 1 and 5, and validation is repeated after that step.

## Validation
See the raw reports in [validation](validation/). The desktop host tests MIDI input, block sizes, parameter round-trips, state chunks, finite output and lifecycle. Every preset is rendered for 250 ms in a native DSP audit, with unique rendered fingerprints. Peak range was -41.21 to -9.49 dBFS; slower-attack patches naturally produce lower levels on short test notes. The 240-lane desktop stress test took 0.142 s per second of audio on the development host, not an MPC CPU measurement. Audio samples are four-second rendered demonstrations covering all families. The telemetry ABI test verifies non-automation, macro mapping, actual stereo peaks and advancing LFO scan.

## Remaining device qualification
- Boot and load on Live III with the supported firmware; confirm user preset browsing and project recall.
- Confirm all six function keys, sub-tabs, Q-Links and telemetry repaint on the physical touchscreen.
- Profile single and multiple instances, voice bursts, large projects and sustained polyphony for audio dropouts.
- Audition all parts and tails, revise gain staging and patch balance by ear.
- Measure aliasing in aggressive sync/phase-warp modes and refine where necessary.

The current release has no user wavetable import/editor, sample/granular/spectral oscillator, arbitrary modulation matrix or audio spectrum/oscilloscope. Synthetic acoustic-like presets are synthesis approximations, not multisampled acoustic instruments. No claim of commercial-product feature parity is made.
