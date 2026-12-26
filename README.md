# Cloudveil

Cloudveil is an early atmospheric synth instrument for Windows DAWs that support VST3.

## Build
The GitHub Actions workflow builds the Windows x64 VST3 when code is pushed to `main`, or when manually started from the Actions tab. The resulting artifact is named `Cloudveil-Windows-VST3`.

## Current prototype
- MIDI-playable sine-based synth voice with a soft upper harmonic
- 16-voice polyphony
- Space and Tone controls
- Dark purple interface

This is an initial prototype, not a finished preset-rich instrument. It has not yet been validated in every DAW. Built with JUCE 8.0.6.
