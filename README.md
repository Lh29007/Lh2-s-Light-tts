# Lh2's Light TTS

Light TTS is a small Android/Termux command-line frontend with selectable local TTS backends.

## Android binaries

Every push to `main` builds and publishes the two executables directly into this repository:

- `bin/armeabi-v7a/light-tts` for 32-bit ARM Android
- `bin/arm64-v8a/light-tts` for 64-bit ARM Android

After the workflow finishes, update an existing clone with `git pull`. The CI smoke check inspects the Android ELF instead of trying to execute it on the Linux runner. The publishing commit uses `[skip ci]` to avoid a build loop.

## Backends

### eSpeak NG (default)

Install in Termux with `pkg install espeak` and run:

```sh
./bin/armeabi-v7a/light-tts "Hello from Light TTS"
```

### sherpa-onnx (Piper/VITS models)

Light TTS exposes a command-line adapter for the upstream `sherpa-onnx-offline-tts` executable. Install/build that executable separately for your Android ABI, and download a compatible Piper/VITS ONNX model. The adapter does not bundle sherpa-onnx or model weights.

```sh
./bin/armeabi-v7a/light-tts --backend sherpa \
  --model ./voice/model.onnx \
  --tokens ./voice/tokens.txt \
  --lexicon ./voice/lexicon.txt \
  --output speech.wav \
  "Hello from a neural voice"
```

The lexicon is optional for models that do not require one. Speaker selection is available with `--sid NUMBER`.

The sherpa adapter currently targets the upstream VITS/Piper CLI arguments. eSpeak-specific `--voice`, `--speed`, and `--pitch` are not applied by the sherpa backend.

## Updating

```sh
git pull
```

Then use the binary matching the Android ABI. Check with `getprop ro.product.cpu.abi`.

## Important

- The CLI binary is compiled for Android API 24+.
- sherpa-onnx and ONNX model files are separate dependencies and are not downloaded automatically.
- The Redmi A3's ARMv7a compatibility does not guarantee that every neural model will run quickly or fit in memory. Start with a small Piper voice and measure it.
- No Cyn voice is included yet. A compatible voice model and its license must be assessed separately.

## License

Light TTS source: MIT. sherpa-onnx, eSpeak NG, and third-party voice models retain their own licenses.
