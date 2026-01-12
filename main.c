#include "wav.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int main(int argc, char *argv[]) {
    if (argc < 4 || (argc - 2) % 2 != 0) {
        fprintf(stderr, "Usage: %s <wav_file> <bit_pos1a> <bit_pos1b> [<bit_pos2a> <bit_pos2b> ...]\n", argv[0]);
        fprintf(stderr, "All bit positions must be integers (1-based), in pairs.\n");
        return 1;
    }

    const char *wav_filename = argv[1];
    int num_pairs = (argc - 2) / 2;

    int (*pairs)[2] = malloc(num_pairs * sizeof(int[2]));
    if (!pairs) {
        fprintf(stderr, "Error: Could not allocate memory for pairs\n");
        return 1;
    }

    // Parse argument pairs
    for (int i = 0; i < num_pairs; ++i) {
        pairs[i][0] = atoi(argv[2 + i * 2]);
        pairs[i][1] = atoi(argv[3 + i * 2]);
        if (pairs[i][0] < 1 || pairs[i][1] < 1) {
            fprintf(stderr, "Error: Bit positions must be positive integers\n");
            free(pairs);
            return 1;
        }
    }

    WAVFile *wav = wav_open(wav_filename);
    if (!wav) {
        free(pairs);
        return 1;
    }

    // Set bit pairs - they will be applied automatically during save
    wav_set_bit_pairs(wav, pairs, num_pairs);

    // Build output filename with bit pairs
    // Extract base filename (without extension)
    char out_filename[1024];
    const char *last_dot = strrchr(wav_filename, '.');
    const char *last_slash = strrchr(wav_filename, '/');
    
    size_t base_len;
    const char *base_start;
    
    if (last_slash) {
        base_start = last_slash + 1;
    } else {
        base_start = wav_filename;
    }
    
    if (last_dot && last_dot > base_start) {
        base_len = last_dot - base_start;
    } else {
        base_len = strlen(base_start);
    }
    
    // Build filename: base_flipped_1_16_2_15.wav
    char *out_ptr = out_filename;
    size_t remaining = sizeof(out_filename);
    
    // Copy base filename
    size_t copied = snprintf(out_ptr, remaining, "%.*s", (int)base_len, base_start);
    if (copied < remaining) {
        out_ptr += copied;
        remaining -= copied;
    }
    
    // Add "_flipped"
    copied = snprintf(out_ptr, remaining, "_flipped");
    if (copied < remaining) {
        out_ptr += copied;
        remaining -= copied;
    }
    
    // Add bit pairs
    for (int i = 0; i < num_pairs && remaining > 0; i++) {
        copied = snprintf(out_ptr, remaining, "_%d_%d", pairs[i][0], pairs[i][1]);
        if (copied < remaining) {
            out_ptr += copied;
            remaining -= copied;
        }
    }
    
    // Add extension if original had one
    if (last_dot && last_dot > base_start) {
        snprintf(out_ptr, remaining, "%s", last_dot);
    }

    if (wav_save(out_filename, wav) != 0) {
        fprintf(stderr, "Error: Could not write output WAV file\n");
        wav_free(wav);
        free(pairs);
        return 1;
    }

    printf("Bit flips applied. Output written to: %s\n", out_filename);

    wav_free(wav);
    free(pairs);
    return 0;
}
