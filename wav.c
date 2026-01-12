#include "wav.h"

// Open and read a WAV file
WAVFile* wav_open(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        return NULL;
    }
    
    WAVFile *wav = (WAVFile*)malloc(sizeof(WAVFile));
    if (!wav) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        fclose(file);
        return NULL;
    }
    
    // Initialize bit pairs to NULL
    wav->bit_pairs = NULL;
    wav->num_bit_pairs = 0;
    
    // Read WAV header
    if (fread(&wav->header, sizeof(WAVHeader), 1, file) != 1) {
        fprintf(stderr, "Error: Could not read WAV header\n");
        free(wav);
        fclose(file);
        return NULL;
    }
    
    // Verify it's a valid WAV file
    if (strncmp(wav->header.riff, "RIFF", 4) != 0 ||
        strncmp(wav->header.wave, "WAVE", 4) != 0) {
        fprintf(stderr, "Error: Not a valid WAV file\n");
        free(wav);
        fclose(file);
        return NULL;
    }
    
    // Check for PCM format
    if (wav->header.audio_format != 1) {
        fprintf(stderr, "Warning: Audio format is not PCM (format: %d)\n", 
                wav->header.audio_format);
    }
    
    // Check for supported bit depths (16 or 24)
    if (wav->header.bits_per_sample != 16 && wav->header.bits_per_sample != 24) {
        fprintf(stderr, "Error: Unsupported bit depth: %d bits (only 16 and 24 bits supported)\n",
                wav->header.bits_per_sample);
        free(wav);
        fclose(file);
        return NULL;
    }
    
    // Check for mono or stereo
    if (wav->header.num_channels != 1 && wav->header.num_channels != 2) {
        fprintf(stderr, "Error: Unsupported number of channels: %d (only mono and stereo supported)\n",
                wav->header.num_channels);
        free(wav);
        fclose(file);
        return NULL;
    }
    
    // Store original bit depth
    wav->original_bits_per_sample = wav->header.bits_per_sample;
    
    // Calculate number of samples
    uint32_t bytes_per_sample = wav->header.bits_per_sample / 8;
    wav->num_samples = wav->header.data_size / bytes_per_sample / wav->header.num_channels;
    
    // Allocate memory for samples (always stored as 16-bit)
    uint32_t total_samples = wav->num_samples * wav->header.num_channels;
    wav->samples = (int16_t*)malloc(total_samples * sizeof(int16_t));
    if (!wav->samples) {
        fprintf(stderr, "Error: Memory allocation for samples failed\n");
        free(wav);
        fclose(file);
        return NULL;
    }
    
    // Read and convert audio data based on bit depth
    if (wav->header.bits_per_sample == 16) {
        // Read 16-bit samples directly
        size_t samples_read = fread(wav->samples, sizeof(int16_t), total_samples, file);
        if (samples_read != total_samples) {
            fprintf(stderr, "Warning: Expected %u samples, read %zu\n", total_samples, samples_read);
        }
    } else if (wav->header.bits_per_sample == 24) {
        // Read 24-bit samples and convert to 16-bit
        uint8_t *buffer = (uint8_t*)malloc(wav->header.data_size);
        if (!buffer) {
            fprintf(stderr, "Error: Memory allocation for 24-bit buffer failed\n");
            free(wav->samples);
            free(wav);
            fclose(file);
            return NULL;
        }
        
        size_t bytes_read = fread(buffer, 1, wav->header.data_size, file);
        if (bytes_read != wav->header.data_size) {
            fprintf(stderr, "Warning: Expected %u bytes, read %zu\n", wav->header.data_size, bytes_read);
        }
        
        // Convert 24-bit samples to 16-bit
        // 24-bit samples are stored as 3 bytes (little-endian)
        for (uint32_t i = 0; i < total_samples; i++) {
            uint32_t byte_idx = i * 3;
            if (byte_idx + 2 < bytes_read) {
                // Read 24-bit little-endian value
                int32_t sample_24 = (int32_t)buffer[byte_idx] | 
                                   ((int32_t)buffer[byte_idx + 1] << 8) | 
                                   ((int32_t)buffer[byte_idx + 2] << 16);
                // Sign extend if negative (24-bit signed)
                if (sample_24 & 0x800000) {
                    sample_24 |= 0xFF000000;
                }
                // Convert to 16-bit (shift right by 8 bits)
                wav->samples[i] = (int16_t)(sample_24 >> 8);
            }
        }
        
        free(buffer);
    }
    
    fclose(file);
    return wav;
}

// Flip bits in stream based on configured bit pairs
// Bit positions are 1-16 within each sample (1 = LSB, 16 = MSB)
// The swap is applied to EVERY sample in the audio data
void flip_bits_in_stream(WAVFile *wav) {
    if (!wav || !wav->samples || wav->num_samples == 0 || !wav->bit_pairs || wav->num_bit_pairs == 0) {
        return;
    }

    // Total number of samples (all channels)
    uint32_t total_samples = wav->num_samples * wav->header.num_channels;
    int16_t *samples = wav->samples;

    // For each bit pair, apply the swap to every sample
    for (int p = 0; p < wav->num_bit_pairs; ++p) {
        int bit_a_pos = wav->bit_pairs[p][0]; // 1-indexed (1-16)
        int bit_b_pos = wav->bit_pairs[p][1]; // 1-indexed (1-16)

        // Validate bit positions are within 1-16 range
        if (bit_a_pos < 1 || bit_a_pos > 16 || bit_b_pos < 1 || bit_b_pos > 16) {
            continue;
        }

        // Convert to 0-indexed for bit manipulation
        int ba = bit_a_pos - 1; // 0-15
        int bb = bit_b_pos - 1; // 0-15

        // Apply the bit swap to EVERY sample
        for (uint32_t i = 0; i < total_samples; i++) {
            // Extract bits from this sample
            uint16_t bit_a = (samples[i] >> ba) & 1;
            uint16_t bit_b = (samples[i] >> bb) & 1;

            // Swap bits: if they're different, flip both to swap their values
            if (bit_a != bit_b) {
                // Flip both bits to swap their values
                samples[i] ^= (1 << ba);
                samples[i] ^= (1 << bb);
            }
        }
    }
}

// Set bit pairs for flipping
void wav_set_bit_pairs(WAVFile *wav, int pairs[][2], int num_pairs) {
    if (!wav) return;
    
    // Free existing pairs if any
    if (wav->bit_pairs) {
        free(wav->bit_pairs);
    }
    
    if (num_pairs > 0 && pairs) {
        wav->bit_pairs = malloc(num_pairs * sizeof(int[2]));
        if (wav->bit_pairs) {
            memcpy(wav->bit_pairs, pairs, num_pairs * sizeof(int[2]));
            wav->num_bit_pairs = num_pairs;
        } else {
            wav->num_bit_pairs = 0;
        }
    } else {
        wav->bit_pairs = NULL;
        wav->num_bit_pairs = 0;
    }
}

// Save a WAV file (always outputs 16-bit)
int wav_save(const char *filename, WAVFile *wav) {
    if (!wav || !wav->samples) {
        fprintf(stderr, "Error: Invalid WAV file structure\n");
        return -1;
    }
    
    // Apply bit flipping before saving
    flip_bits_in_stream(wav);
    
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: Could not create file '%s'\n", filename);
        return -1;
    }
    
    // Create output header (always 16-bit)
    WAVHeader output_header = wav->header;
    output_header.bits_per_sample = 16;
    output_header.data_size = wav->num_samples * wav->header.num_channels * 2; // 2 bytes per 16-bit sample
    output_header.file_size = 36 + output_header.data_size;
    output_header.byte_rate = output_header.sample_rate * output_header.num_channels * 2;
    output_header.block_align = output_header.num_channels * 2;
    
    // Write header
    if (fwrite(&output_header, sizeof(WAVHeader), 1, file) != 1) {
        fprintf(stderr, "Error: Could not write WAV header\n");
        fclose(file);
        return -1;
    }
    
    // Write audio data (always 16-bit)
    size_t samples_to_write = wav->num_samples * wav->header.num_channels;
    size_t samples_written = fwrite(wav->samples, sizeof(int16_t), 
                                    samples_to_write, file);
    if (samples_written != samples_to_write) {
        fprintf(stderr, "Error: Could not write all samples\n");
        fclose(file);
        return -1;
    }
    
    fclose(file);
    return 0;
}

// Free WAV file memory
void wav_free(WAVFile *wav) {
    if (wav) {
        if (wav->samples) {
            free(wav->samples);
        }
        if (wav->bit_pairs) {
            free(wav->bit_pairs);
        }
        free(wav);
    }
}

// Print WAV file information
void wav_print_info(WAVFile *wav) {
    if (!wav) {
        printf("Error: Invalid WAV file\n");
        return;
    }
    
    printf("WAV File Information:\n");
    printf("  Format: %s\n", wav->header.audio_format == 1 ? "PCM" : "Other");
    printf("  Channels: %d %s\n", wav->header.num_channels, 
           wav->header.num_channels == 1 ? "(mono)" : "(stereo)");
    printf("  Sample Rate: %u Hz\n", wav->header.sample_rate);
    printf("  Original Bits per Sample: %d\n", wav->original_bits_per_sample);
    printf("  Output Bits per Sample: 16 (always)\n");
    printf("  Byte Rate: %u bytes/sec\n", wav->header.byte_rate);
    printf("  Block Align: %d bytes\n", wav->header.block_align);
    printf("  Data Size: %u bytes\n", wav->header.data_size);
    printf("  Number of Samples: %u\n", wav->num_samples);
    printf("  Duration: %.2f seconds\n", 
           (double)wav->num_samples / wav->header.sample_rate);
}

