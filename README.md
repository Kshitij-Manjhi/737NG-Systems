# 737NG-Systems

**737NG-Systems** is an external C++ application for **Microsoft Flight Simulator X: Steam Edition (FSX: SE)**. It connects to FSX through SimConnect, reads aircraft altitude data, and plays configurable landing callouts through WAV audio files.

## Features

- Connects to FSX through SimConnect.
- Reads the aircraft's radio height, indicated altitude, and decision-height setting.
- Plays callouts for approaching minimums, minimums, and selected radio-height thresholds.
- Lets you use custom callout sounds by changing their file paths in `config.ini`.
- Includes a sound-test option so you can check the configured callout audio.

The current callouts include **2500, 1000, 500, 400, 300, 200, 100, 50, 40, 30, 20, and 10 feet**, plus **Approaching Minimums** and **Minimums**.

## Prerequisites

To run the application, you need:

- A Windows PC capable of running the supplied Win32 (x86) build.
- **FSX: Steam Edition**.
- **Microsoft Flight Simulator SimConnect Client v10.0.62615.0** installed. Having FSX installed does not always mean this required client runtime is available.
- The `config.ini` file and the WAV files referenced by it.

### Install the required SimConnect runtime

1. Open Steam and go to your **Library**.
2. Right-click **Microsoft Flight Simulator X: Steam Edition** and select **Properties**.
3. Open **Installed Files** and select **Browse** to open the FSX installation folder.
4. In the FSX folder that opened, open the folders below **one at a time, in this order**:

   ```text
   FSX installation folder
   └── SDK
       └── Core Utilities Kit
           └── SimConnect SDK
               └── LegacyInterfaces
                   └── FSX-SE
                       └── SimConnect.msi
   ```

   When you reach the **FSX-SE** folder, you should see **`SimConnect.msi`** inside it.

5. Double-click **`SimConnect.msi`**.
6. Follow the instructions in the installer to complete the installation. This installs **Microsoft Flight Simulator SimConnect Client v10.0.62615.0**.

Start FSX before using the application if you want to receive live aircraft data. If Windows displays a *side-by-side configuration* error before the console opens, a required assembly/runtime may be missing or incompatible. Check that **Microsoft Flight Simulator SimConnect Client v10.0.62615.0** is installed. The application cannot connect to FSX if the required SimConnect runtime is unavailable.

## Installation and use

1. Download and extract the release ZIP to a folder of your choice. [Download 737NG-Systems](https://github.com/Kshitij-Manjhi/737NG-Systems/releases)
2. Keep `737NG-Systems.exe`, `config.ini`, and the `Sounds` folder together as shown below.
3. Check that the paths in `config.ini` match the sound files you have.
4. Start FSX: Steam Edition.
5. Run `737NG-Systems.exe`.
6. Use the console menu:
   - `1` — Start 737NG-Systems and connect to FSX.
   - `2` — Play the configured callouts in sequence as an audio test.
   - `0` — Exit the application.
7. While the live connection is running, press a key in the console to interrupt the connection loop and return from the running session.

Example folder layout:

```text
737NG-Systems/
├── 737NG-Systems.exe
├── config.ini
└── Sounds/
    ├── Approaching Minimums.wav
    ├── Minimums.wav
    ├── Twenty Five Hundred.wav
    ├── One Thousand.wav
    ├── Five Hundred.wav
    ├── Four Hundred.wav
    ├── Three Hundred.wav
    ├── Two Hundred.wav
    ├── One Hundred.wav
    ├── Fifty.wav
    ├── Forty.wav
    ├── Thirty.wav
    ├── Twenty.wav
    └── Ten.wav
```

The executable looks for `config.ini` in the same directory as the executable. Relative sound paths in the configuration are resolved from that directory, not from the folder the command prompt happens to be using.

## Configure your callout sounds

Open `config.ini` in a text editor. The application reads sound entries from the `[Audio]` section. Each setting name is a key used by the program, and its value is the path to the WAV file to play.

Example configuration:

```ini
[Audio]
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

### Replace a sound

1. Put your replacement WAV file in the `Sounds` folder.
2. Either give it the same filename as the sound you are replacing, or update that setting in `config.ini`.
3. Save `config.ini` and run the audio test from the application menu.

For example, to use a different minimums sound:

```ini
Minimums=Sounds\My Minimums.wav
```

Make sure `Sounds\My Minimums.wav` exists. The file should be a WAV format supported by Windows `PlaySoundW`.

### Use an absolute path instead

Absolute paths are supported too, for example:

```ini
Minimums=D:\MyAudio\My Minimums.wav
```

## Troubleshooting

### The app shows a side-by-side configuration error before opening

Windows may be unable to load the required SimConnect assembly or another runtime dependency. Check the exact Windows error/activation trace and confirm that **Microsoft Flight Simulator SimConnect Client v10.0.62615.0** is installed.

### The app keeps waiting to connect

- Make sure FSX: Steam Edition is running.
- Confirm that **Microsoft Flight Simulator SimConnect Client v10.0.62615.0** is installed.
- Check that FSX has not been launched in Safe Mode.

### A callout does not play

- Confirm `config.ini` is beside `737NG-Systems.exe`.
- Check that the setting is inside the `[Audio]` section and its key matches the key used by the program.
- Verify that the path and filename are correct, including spaces and the `.wav` extension.
- Ensure the WAV file exists and can be played by Windows.
- Choose option `2` in the console menu to test the configured callouts.
