# Bitswapper

A C tool for swapping bits in WAV audio files. The program allows you to swap specific bit positions within each 16-bit audio sample, which can be used for audio steganography, watermarking, or experimental audio processing.

## Features

- Open and read WAV files (PCM format, 16-bit or 24-bit input)
- Accept mono and stereo files
- Always output 16-bit WAV files (converts 24-bit to 16-bit automatically)
- Swap bits within each sample based on bit position pairs
- Bit positions are 1-indexed (1 = LSB, 16 = MSB)
- Operations are applied to every sample in the audio data
- Output filenames include the bit pairs used

## Building

```bash
make
```

This will create an executable named `bitswapper`.

## Usage

```bash
./bitswapper <wav_file> <bit_pos1a> <bit_pos1b> [<bit_pos2a> <bit_pos2b> ...]
```

### Arguments

- `<wav_file>` - Input WAV file to process
- `<bit_pos1a> <bit_pos1b>` - First pair of bit positions to swap (1-16, where 1 is LSB and 16 is MSB)
- `[<bit_pos2a> <bit_pos2b> ...]` - Additional bit position pairs (optional)

### Examples

**Swap bits 1 and 16 in every sample:**
```bash
./bitswapper input.wav 1 16
```
Output: `input_flipped_1_16.wav`

**Swap multiple bit pairs:**
```bash
./bitswapper input.wav 1 16 2 15 3 14
```
Output: `input_flipped_1_16_2_15_3_14.wav`

**Swap bits 7 and 11, and bits 9 and 3:**
```bash
./bitswapper input.wav 7 11 9 3
```
Output: `input_flipped_7_11_9_3.wav`

### How It Works

1. Opens the input WAV file (supports 16-bit or 24-bit, mono or stereo)
2. Converts 24-bit samples to 16-bit if needed
3. For each bit position pair specified:
   - Finds the two bit positions within each 16-bit sample
   - If the bits differ, swaps their values
   - Applies this swap to **every sample** in the audio data
4. Saves the modified audio as a 16-bit WAV file
5. Output filename includes the bit pairs used (e.g., `input_flipped_1_16.wav`)

### Bit Position Reference

- Bit 1 = Least Significant Bit (LSB)
- Bit 16 = Most Significant Bit (MSB)
- Bits are numbered 1-16 within each sample
- The swap operation is applied to every sample independently

## Project Structure

- `wav.h` / `wav.c` - WAV file I/O functions (open, save, convert)
- `bitflip.h` / `bitflip.c` - Portable bit swapping module (can be used independently)
- `main.c` - Command-line interface and program entry point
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

## Bit Swapping Details

- **Bit positions**: 1-indexed (1 = LSB, 16 = MSB)
- **Scope**: Applied to every sample in the audio data
- **Behavior**: Only swaps bits if they have different values (if bits are the same, no change occurs)
- **Portable module**: The `bitflip.c` module can be used independently in other projects

## Use Cases

- Audio steganography (hiding data in audio)
- Audio watermarking
- Experimental audio processing
- Testing audio algorithms
- Creating subtle audio artifacts

## Cleaning Up

To remove compiled files:

```bash
make clean
```

