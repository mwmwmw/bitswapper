#ifndef BITFLIP_H
#define BITFLIP_H

#include <stdint.h>

/**
 * Swap bits in 16-bit samples based on bit position pairs.
 * 
 * For each sample in the array, swaps the specified bit positions if they differ.
 * Bit positions are 1-indexed (1 = LSB, 16 = MSB).
 * 
 * @param samples      Array of 16-bit signed integer samples
 * @param num_samples  Number of samples in the array
 * @param pairs        Array of bit position pairs to swap. Each pair is [bit_a, bit_b]
 * @param num_pairs    Number of bit pairs
 * 
 * Example: To swap bits 1 and 16 in every sample:
 *   int pairs[1][2] = {{1, 16}};
 *   bitflip_swap_bits(samples, 1000, pairs, 1);
 */
void bitflip_swap_bits(int16_t *samples, uint32_t num_samples, int pairs[][2], int num_pairs);

#endif // BITFLIP_H

