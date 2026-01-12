#ifndef WAV_H
#define WAV_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// WAV file header structure (44 bytes)
typedef struct {
    // RIFF header
    char riff[4];           // "RIFF"
    uint32_t file_size;     // File size - 8
    char wave[4];           // "WAVE"
    
    // Format chunk
    char fmt[4];            // "fmt "
    uint32_t fmt_size;      // Format chunk size (usually 16)
    uint16_t audio_format;  // 1 = PCM
    uint16_t num_channels;  // 1 = mono, 2 = stereo
    uint32_t sample_rate;   // Samples per second
    uint32_t byte_rate;     // Bytes per second
    uint16_t block_align;   // Bytes per sample frame
    uint16_t bits_per_sample; // Bits per sample
    
    // Data chunk
    char data[4];           // "data"
    uint32_t data_size;     // Data chunk size
} WAVHeader;

// WAV file structure
typedef struct {
    WAVHeader header;
    int16_t *samples;       // Audio samples (always stored as 16-bit signed integers)
    uint32_t num_samples;   // Total number of samples
    uint16_t original_bits_per_sample; // Original bit depth (for reference)
    // Bit flipping configuration
    int (*bit_pairs)[2];    // Array of bit position pairs to flip
    int num_bit_pairs;      // Number of bit pairs
} WAVFile;

// Function declarations
WAVFile* wav_open(const char *filename);
int wav_save(const char *filename, WAVFile *wav);
void wav_free(WAVFile *wav);
void wav_print_info(WAVFile *wav);
void wav_set_bit_pairs(WAVFile *wav, int pairs[][2], int num_pairs);
void flip_bits_in_stream(WAVFile *wav);

#endif // WAV_H

