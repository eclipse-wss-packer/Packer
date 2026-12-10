/**
 * @defgroup CogPackerSwc CogPackerSwc
 * @{
 * @file CogPackerSwc.h
 * @brief CogPacker Software Component
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

/* Declare the module as defined. */
#if !defined(COGPACKERSWC_H)
#define COGPACKERSWC_H

#include "CogPackerMacros.h"
#include "Rte_CogPackerSwc.h"

/** @brief State when the ignition is off. */
#define COGPACKER_STATE_OFF  0U
/** @brief State when executing. */
#define COGPACKER_STATE_EXEC 1U

/***************************************************************************/
/*  Function declarations.                                                 */
/***************************************************************************/

UINT8 CogPackerSwc_GetMainStatePacker(void);
UINT8 CogPackerSwc_GetMainStateSender(void);
UINT8 CogPackerSwc_IsMemoryInitialized(void);
UINT8 CogPackerSwc_GetRTESendError(void);


#endif /* !defined(COGPACKERSWC_H) */

/** @}  */
