#if !defined(COG_PACKER_MACROS_H)
#define COG_PACKER_MACROS_H

/**
 * @addtogroup CogPacker
 * @{
 * @file CogPackerMacros.h
 * @brief This file contains the public macros for the CogPacker core.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

#include "Platform_Types.h"
#include "Compiler.h"


typedef char CHAR;         /**< @brief Plain character. */
typedef uint8 UINT8;       /**< @brief Unsigned  8 bit integer register. */
typedef sint8 INT8;        /**< @brief Signed  8 bit integer register. */
typedef uint16 UINT16;     /**< @brief Unsigned 16 bit integer register. */
typedef sint16 INT16;      /**< @brief Signed 16 bit integer register. */
typedef uint32 UINT32;     /**< @brief Unsigned 32 bit integer register. */
typedef sint32 INT32;      /**< @brief Signed 32 bit integer register. */
typedef uintptr UINTPTR_T; /**< @brief Unsigned 32/64 bit pointer integer register. */
typedef boolean BOOL;      /**< @brief Boolean with values ND_TRUE or ND_FALSE. */
typedef float32 FLOAT32;   /**< @brief 32 bit floating point type. */

#if defined(ND_TYPES_64)
typedef uint64 UINT64;   /**< @brief Unsigned 64 bit integer type. */
typedef sint64 INT64;    /**< @brief Signed 64 bit integer type. */
typedef float64 FLOAT64; /**< @brief 64 bit floating point type. */
#endif

#if !defined(INT8_MAX)
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT8_MAX   0x7F // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT8_MIN   (-INT8_MAX - 1) // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define UINT8_MAX  0xFFU // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT16_MAX  0x7FFF // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT16_MIN  (-INT16_MAX - 1) // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define UINT16_MAX 0xFFFFU // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT32_MAX  0x7FFFFFFF // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT32_MIN  (-INT32_MAX - 1) // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define UINT32_MAX 0xFFFFFFFFU // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#if defined(ND_TYPES_64) // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define UINT64_MAX 0xFFFFFFFFFFFFFFFFULL // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT64_MAX  0x7FFFFFFFFFFFFFFFLL // #MISRA2012<21.1>
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define INT64_MIN  (-INT64_MAX - 1) // #MISRA2012<21.1>
#endif
#endif

#if !defined(CHAR_MAX)
// MISRA2012 [PCCB 2021-06-21] Defined only if previously undefined.
#define CHAR_MAX 127 // #MISRA2012<21.1>
#endif

#if !defined(FLT_MAX)
// MISRA2012 [PCCB 2019-10-29] Defined only if previously undefined.
#define FLT_MAX 3.402823466e+38F // #MISRA2012<21.1>
#endif

#define ND_TRUE  ((BOOL) 1)
#define ND_FALSE ((BOOL) 0)

#if !defined(TRUE)
#define TRUE ((boolean) 1)
#endif
#if !defined(FALSE)
#define FALSE ((boolean) 0)
#endif

#define ND_VARIABLE_NOT_USED(variable)                                                                                             \
    do                                                                                                                             \
    {                                                                                                                              \
        ((void) (variable)); /*lint -save -e9036 */                                                                                \
    } while (ND_FALSE)       /*lint -restore */



#if defined(ND_UNITTEST)
#define ND_STATIC
#else
#define ND_STATIC static
#endif

#if defined(ND_INLINE)
#undef ND_INLINE
#endif
#define ND_INLINE LOCAL_INLINE

// MISRA2012 [PCCB 2017-02-23] ## Operator used to create dummy name for static assert check, not used anywhere.
#define ND_ASSERT_CONCAT_(a, b)   a##b // #MISRA2012<20.10>
// MISRA2012 [PCCB 2017-02-23] ## Operator used to create dummy name for static assert check, not used anywhere.
#define ND_ASSERT_CONCAT(a, b, c) ND_ASSERT_CONCAT_(a##c, b) // #MISRA2012<20.10>
/** Suppress MISRA 13.6 (9006, 9089) only in static assertion macro expansions.
 *  Getter calls in sizeof/type operands are unevaluated and have no side effects.
 */
/*lint -emacro(9006 9089, ND_STATIC_ASSERT, ND_STATIC_ASSERT_TYPE, ND_STATIC_ASSERT_ARRAY_CAPACITY) */
/** Leave this wrapper unexpanded during preprocessing so target diagnostics also apply
 *  to mystified assertions. TASKING W515 warns about intentional sizeof getter operands.
 */
#if !defined(ND_PREPROCESSING)
#if defined(__TASKING__)
#define ND_STATIC_ASSERT_VALUE(e) (_Pragma("warning 515")(e) _Pragma("warning restore"))
#else
#define ND_STATIC_ASSERT_VALUE(e) (e)
#endif
#endif

#define ND_STATIC_ASSERT(e, t)                                                                                                     \
    enum                                                                                                                           \
    {                                                                                                                              \
        ND_ASSERT_CONCAT(assert_line_, __LINE__, t) = 1 / ND_STATIC_ASSERT_VALUE((e) ? 1 : 0)                                      \
    }

/** Assert that two unevaluated expressions have compatible C types on GCC and Clang.
 *  Supporting toolchains opt in with ND_ENABLE_GNU_TYPE_ASSERTS, including during mystification.
 *  The fallback remains a declaration so callers can precede other C89 declarations.
 */
#define ND_STATIC_ASSERT_TYPE(a, b) ND_STATIC_ASSERT(__builtin_types_compatible_p(__typeof__(a), __typeof__(b)), _ND_TYPE)
/** Check fixed-size array capacity without evaluating the input. Pointer extents are unknown. */
#define ND_STATIC_ASSERT_ARRAY_CAPACITY(a, count)                                                                                  \
    ND_STATIC_ASSERT(__builtin_types_compatible_p(__typeof__(a), __typeof__(&(a)[0]))                                              \
                         || (sizeof(a) >= ((count) * sizeof((a)[0]))),                                                             \
                     _ND_ARRAY_CAPACITY)

/* External CogPacker builds use the same assert-and-guard pattern as NDS. */
#if !defined(ND_DYNAMIC_ASSERT)
#define ND_DYNAMIC_ASSERT(x) ((void) 0)
#endif

// ALG macros

/**  @brief Macro to set bits.
 *
 *  Macro to set bits.
 *
 *  @sut SUT_ND_SET_BITS()
 */
#define ND_SET_BITS(var, mask) ((var) |= (mask))

/**  @brief Macro to set a bit.
 *
 *  Macro to set a bit.
 *
 *  @sut SUT_ND_SET_BIT()
 */
#define ND_SET_BIT(var, bit) (ND_SET_BITS((var), 1U << (bit)))

/**  @brief Macro to clear bits.
 *
 *  Macro to clear bits.
 *
 *  @sut SUT_ND_CLEAR_BITS()
 */
#define ND_CLEAR_BITS(var, mask) ((var) &= (~(mask)))

/**  @brief Macro to clear a bit.
 *
 *  Macro to clear a bit.
 *
 *  @sut SUT_ND_CLEAR_BIT()
 */
#define ND_CLEAR_BIT(var, bit) (ND_CLEAR_BITS((var), 1U << (bit)))

/**  @brief Macro to check if bits are set.
 *
 *  Macro to check if bits are set.
 *
 *  @sut SUT_ND_BITS_HIGH()
 */
#define ND_BITS_HIGH(var, mask) (((mask) & (var)) != 0U)

/**  @brief Macro to check if a bit is set.
 *
 *  Macro to check if a bit is set.
 *
 *  @sut SUT_ND_BIT_HIGH()
 */
#define ND_BIT_HIGH(var, bit) (ND_BITS_HIGH((var), 1U << (bit)))

/**  @brief Macro to check if bits are not set.
 *
 *  Macro to check if bits are not set.
 *
 *  @sut SUT_ND_BITS_LOW()
 */
#define ND_BITS_LOW(var, mask) (((mask) & (var)) == 0U)

/**  @brief Macro to check if a bit is not set.
 *
 *  Macro to check if a bit is not set.
 *
 *  @sut SUT_ND_BIT_LOW()
 */
#define ND_BIT_LOW(var, bit) (ND_BITS_LOW((var), 1U << (bit)))

/**
 *  @brief Macro for calculating max value.
 *  Macro for calculating max value.
 *
 *  @sut SUT_ND_MAX()
 */
#if !defined(MAX)
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

/**
 *  @brief Macro for calculating min value.
 *
 *  Macro for calculating max value.
 *
 *  @sut SUT_ND_MIN()
 */
#if !defined(MIN)
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

/**
 *  @brief Macro for range check (returns TRUE if ABS(x) < a).
 *
 *  Macro for range check (returns TRUE if ABS(x) < a).
 *
 *  @sut SUT_ND_ABS_CHECK_LT()
 */
#define ABS_CHECK_LT(x, a) (((x) > (-(a))) && ((x) < (a)))

#endif // COG_PACKER_MACROS_H

/**  @} */
