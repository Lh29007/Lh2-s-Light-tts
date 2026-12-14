# Lh2's Light TTS

Version **0.1.0** is a minimal offline TTS prototype for Android / Termux.

## Android builds

GitHub Actions compiles two separate native executables:

- `armeabi-v7a`: 32-bit ARM Android
- `arm64-v8a`: 64-bit ARM Android

## What 0.1 does

The C++ command-line program calls the locally installed **eSpeak NG** engine to create WAV files. English is the default voice. No cloud API, Python runtime, or Docker is needed.

> This is only the first working skeleton. It does not contain Cyn's voice yet. The future Cyn voice will require a compatible trained voice model and inference backend.

## Install on Termux

Install the backend:

```sh
pkg install espeak-ng
```

Download the artifact for your Android ABI from the Actions tab, extract it, then:

```sh
chmod +x light-tts
./light-tts "Hello! This is Light TTS."
```

By default, this creates `speech.wav` in the current directory.

Choose another output file or voice:

```sh
./light-tts --output /sdcard/Download/hello.wav --voice en-us "Hello there."
```

List installed voices:

```sh
espeak-ng --voices
```

## Options

```text
light-tts [--voice VOICE] [--output FILE.wav] [--speed WPM] [--pitch 0..99] TEXT
light-tts --help
```

Defaults: voice `en`, output `speech.wav`, speed 165 WPM, pitch 50.

## Build locally

Install CMake and the Android NDK, then configure for either ABI:

```sh
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" -DANDROID_ABI=armeabi-v7a -DANDROID_PLATFORM=android-24 -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

For the 64-bit binary, replace `armeabi-v7a` with `arm64-v8a`.

## Roadmap

- [x] Minimal native C++ CLI
- [x] English default voice
- [x] WAV output via local eSpeak NG
- [x] Separate ARMv7a and ARM64 GitHub Actions builds
- [ ] Model-based Cyn voice backend
- [ ] Optional voice-conversion stage, after runtime and memory tests
- [ ] Local API integration for Cyn Project

## License

Project source: MIT. eSpeak NG and any future voice models remain subject to their own licenses.
