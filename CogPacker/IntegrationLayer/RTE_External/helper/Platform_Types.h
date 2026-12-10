/***************************************************************************/
/*  Platform types                                                         */
/***************************************************************************/
/*                                                                          */
/*  Minimal public replacement for the AUTOSAR Platform_Types header.       */
/*  Keeps the typedefs used by CogPacker self-contained so the code can     */
/*  build without vendor-specific toolchains.                               */
/*                                                                          */
/***************************************************************************/

#ifndef PLATFORM_TYPES_H_
#define PLATFORM_TYPES_H_

#include <stdbool.h>
#include <stdint.h>

#ifndef TRUE
#define TRUE 1U
#endif

#ifndef FALSE
#define FALSE 0U
#endif

typedef uint8_t boolean;
typedef float float32;
typedef double float64;
typedef int8_t sint8;
typedef int16_t sint16;
typedef int32_t sint32;
typedef int64_t sint64;
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef uintptr_t uintptr;
typedef void Void;

#endif /* PLATFORM_TYPES_H_ */
