# 737NG-Systems

**737NG-Systems** is a standalone C++ application for **Microsoft Flight Simulator X: Steam Edition (FSX: SE)**. It connects to the simulator through SimConnect, reads aircraft radio height, indicated altitude, and decision height, and plays configurable landing callouts from WAV audio files.

## Features

- Connects to FSX: Steam Edition through SimConnect.
- Reads radio height, indicated altitude, and the aircraft's decision-height setting.
- Provides callouts for **Approaching Minimums**, **Minimums**, and selected radio-height thresholds.
- Supports custom WAV files through `config.ini`.
- Includes an audio-test option to play the configured callouts in sequence.
- Uses an audio manager to preload callout sounds and control playback.

The included callouts are **2500, 1000, 500, 400, 300, 200, 100, 50, 40, 30, 20, and 10 feet**, plus **Approaching Minimums** and **Minimums**. The 50-foot-and-below callout trigger points include a small height offset in the current implementation.

## Requirements

- Windows.
- **FSX: Steam Edition**.
- The **Microsoft Flight Simulator SimConnect Client v10.0.62615.0** runtime.
- The matching `config.ini` file and WAV files referenced by it.
- The supplied **Win32 (x86)** build, if using the precompiled release.

Having FSX installed does not necessarily mean the required SimConnect client runtime is installed. If the program fails to start with a side-by-side configuration error, check the runtime and other required Windows dependencies.

### Installing the SimConnect runtime

For the FSX: Steam Edition SDK installation, the installer is typically located under the FSX installation directory at:

```text
SDK\Core Utilities Kit\SimConnect SDK\LegacyInterfaces\FSX-SE\SimConnect.msi
```

If that installer is present, run `SimConnect.msi` and follow its prompts. The exact location may vary depending on how FSX and its SDK components were installed.

## Download and run

1. Open the [GitHub Releases page](https://github.com/Kshitij-Manjhi/737NG-Systems/releases).
2. Download and extract the release ZIP.
3. Keep `737NG-Systems.exe`, `config.ini`, and the `Sounds` folder together.
4. Start FSX: Steam Edition.
5. Run `737NG-Systems.exe` from the extracted release folder.
6. Choose an option from the console menu. You can select an option using its number or type its command:
   - `1` or `Start` — Start the systems application and connect to FSX.
   - `2` or `Test` — Run the audio test.
   - `3` or `Exit` — Close the application.

While the live connection is running, press a key in the console to interrupt the connection loop and return to the menu.

## Configure callout sounds

Open `config.ini` in a text editor. Sound settings are read from the `[Audio]` section. Each setting name is a key used by the application, and its value is the path to the corresponding WAV file. The `Volume` setting controls the audio engine's output volume; the current default is `50` when the setting is absent.

Example:

```ini
[Audio]
Volume=50
ApproachingMinimums=Sounds\Approaching Minimums.wav
Minimums=Sounds\Minimums.wav
TwentyFiveHundred=Sounds\Twenty Five Hundred.wav
OneThousand=Sounds\One Thousand.wav
FiveHundred=Sounds\Five Hundred.wav
FourHundred=Sounds\Four Hundred.wav
ThreeHundred=Sounds\Three Hundred.wav
TwoHundred=Sounds\Two Hundred.wav
OneHundred=Sounds\One Hundred.wav
Fifty=Sounds\Fifty.wav
Forty=Sounds\Forty.wav
Thirty=Sounds\Thirty.wav
Twenty=Sounds\Twenty.wav
Ten=Sounds\Ten.wav
```

### Example: changing the Minimums sound

1. Copy your replacement WAV file into the `Sounds` folder (for example, `Sounds\My Minimums.wav`).
2. Open `config.ini` and change the `Minimums` line to point to that file:

   ```ini
   Minimums=Sounds\My Minimums.wav
   ```

   You can also use an absolute path to a WAV file elsewhere on your computer, including another drive:

   ```ini
   Minimums=D:\MyAudio\My Minimums.wav
   ```

3. Save `config.ini` and run the application again. Use menu option `2` to test the configured callouts.

Keep `config.ini` next to `737NG-Systems.exe`. Ensure the filename and path in each setting match the actual WAV file. The `Volume` value is a percentage, with `50` as the default when the setting is absent.

## Troubleshooting

### The application cannot connect to FSX

- Make sure FSX: Steam Edition is running.
- Confirm that the required SimConnect client runtime is installed.
- Check that FSX has not been launched in Safe Mode.

### The application fails to open with a side-by-side configuration error

Check the Windows error details and confirm that the required SimConnect runtime and other dependencies are installed and compatible with the build.

### A callout is missing or does not play

- Confirm that `config.ini` is next to `737NG-Systems.exe`.
- Check that the entry is under `[Audio]` and its key matches a sound key used by the program.
- Verify that the configured WAV file exists and that the path is correct.
- Review the startup warnings for sound initialisation errors.
- Run the audio test using menu option `2`.

## Project status

This project is under development. Behaviour and packaging may change between releases. Please include your FSX edition, build version, and any displayed error code when reporting a problem.

## Releases

Download precompiled builds from the [Releases page](https://github.com/Kshitij-Manjhi/737NG-Systems/releases).
