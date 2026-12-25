#ifndef MACROS_H
#define MACROS_H

/**
 * @brief Absolute value of @p x
 */
#define ABS(x) ((x) < 0 ? -(x) : (x))

/**
 * @brief Constructs a @c u32 from two 16-bit halves (high << 16 | low)
 */
#define C_32_2_16(high, low) ((high) << 16 | (low))

/**
 * @brief Constructs a @c u16 from two 8-bit halves (high << 8 | low)
 */
#define C_16_2_8(high, low) ((s32)(high) << 8 | (s32)(low))

/**
 * @brief Gets the offset, in bytes, of an element in a struct
 */
#define OFFSET_OF(type, element) ((s32)&(((type *)0)->element))

/**
 * @brief Address of an array element, same value as &(array)[index]
 *
 * The scaled index comes first in the addition (index + base); the compiler
 * orders &array[index] as base + index, which does not match the original code.
 */
#define ELEMENT_AT(array, index) ((__typeof__(&(array)[0]))((index) * sizeof((array)[0]) + (u32)(array)))

/**
 * @brief Gets the number of elements in an array
 */
#define ARRAY_SIZE(a) ((s32)(sizeof((a)) / sizeof((a)[0])))

/**
 * @brief Computes the absolute distance between 2 points on the same axis
 */
#define ABS_DIFF(a, b) ((a) > (b) ? (a) - (b) : (b) - (a))

/**
 * @brief Converts a number to Q16.16 fixed-point format
 */
#define Q_16_16(n) ((s32)((n) * 65536))

/**
 * @brief Performs a modulo (value % mod) operation using bitmasking (power of 2)
 */
#define MOD_AND(value, mod) ((value) & ((mod) - 1))

/**
 * @private
 * @brief Dummy macro for preproc
 */
#define INCBIN(...) {0}

/**
 * @brief Includes a binary file as an array of @c u8
 */
#define INCBIN_U8(path) INCBIN(path)

#endif /* MACROS_H */
