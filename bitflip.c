#include "bitflip.h"

/**
 * Swap bits in 16-bit samples based on bit position pairs.
 * 
 * For each sample in the array, swaps the specified bit positions if they differ.
 * Bit positions are 1-indexed (1 = LSB, 16 = MSB).
 * The swap is applied to EVERY sample in the array.
 */
void bitflip_swap_bits(int16_t *samples, uint32_t num_samples, int pairs[][2], int num_pairs) {
    if (!samples || num_samples == 0 || !pairs || num_pairs == 0) {
        return;
    }

    // For each bit pair, apply the swap to every sample
    for (int p = 0; p < num_pairs; ++p) {
        int bit_a_pos = pairs[p][0]; // 1-indexed (1-16)
        int bit_b_pos = pairs[p][1]; // 1-indexed (1-16)

        // Validate bit positions are within 1-16 range
        if (bit_a_pos < 1 || bit_a_pos > 16 || bit_b_pos < 1 || bit_b_pos > 16) {
            continue;
        }

        // Convert to 0-indexed for bit manipulation
        int ba = bit_a_pos - 1; // 0-15
        int bb = bit_b_pos - 1; // 0-15

        // Apply the bit swap to EVERY sample
        for (uint32_t i = 0; i < num_samples; i++) {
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

