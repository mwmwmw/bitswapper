# WAV File Handler

A simple C project for opening and saving WAV audio files.

## Features

- Open and read WAV files (PCM format, 16-bit or 24-bit input)
- Accept mono and stereo files
- Always output 16-bit WAV files (converts 24-bit to 16-bit automatically)
- Display WAV file information (channels, sample rate, duration, etc.)
- Simple command-line interface

## Building

```bash
make
```

This will create an executable named `bitswapper`.

## Usage

```bash
./bitswapper <input.wav> <output.wav>
```

Example:
```bash
./bitswapper input.wav output.wav
```

The program will:
1. Open the input WAV file (supports 16-bit or 24-bit, mono or stereo)
2. Display file information
3. Save it as a 16-bit WAV file (converts 24-bit to 16-bit if needed)

## Project Structure

- `wav.h` - Header file with WAV structures and function declarations
- `wav.c` - Implementation of WAV file I/O functions
- `main.c` - Main program demonstrating usage
- `Makefile` - Build configuration

## WAV File Format Support

**Input formats:**
- PCM audio format
- 16-bit or 24-bit samples
- Mono (1 channel) or stereo (2 channels)
- Standard WAV file structure (RIFF/WAVE format)

**Output format:**
- Always 16-bit PCM
- Preserves original channel configuration (mono/stereo)
- Preserves original sample rate

## Cleaning Up

To remove compiled files:

```bash
make clean
```

