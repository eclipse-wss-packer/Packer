/**
 * @addtogroup CogPacker
 * @{
 * @file CogPackerDefines.h
 * @brief This file contains the public defines for the CogPacker core.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

// Declare the module as defined.
#if !defined(COGPACKER_DEFINES_H)
#define COGPACKER_DEFINES_H

// Include definitions from other modules.
#include "CogPackerMacros.h"


typedef UINT32 TIC;
typedef UINT16 COG_TIC_TYPE;

#define ND_WHEEL_COUNT 4U /**< @brief Number of wheels used. */

//! Index for front left wheel.
#define ND_FL 0U
//! Index for front right wheel.
#define ND_FR 1U
//! Index for rear left wheel.
#define ND_RL 2U
//! Index for rear right wheel.
#define ND_RR 3U

#define ND_CYCLE_TIME 20

//! Maximum allowed Number Of Cogs on a cog wheel.
#define ND_MAX_NOC 48 // Maximum number of cogs allowed on a cog wheel.

// Cycle time (ms) for the RTE execution function.
// Choose between these supported values [5, 10, 20].
#define CONFIG_COGONBUS_MESSAGE_CYCLE_TIME 10

// Choose between these supported messages sizes in bytes [24, 48, 96]. These must correlate with
// CONFIG_COGONBUS_MESSAGE_CYCLE_TIME. E.g. if CONFIG_COGONBUS_MESSAGE_CYCLE_TIME is set to 10, then CONFIG_COGONBUS_MSG_SIZE must
// be set to 48.
#define CONFIG_COGONBUS_MSG_SIZE 48

#define CONFIG_COGONBUS_BUF_SIZE_PER_100_MS 480
#define CONFIG_COGONBUS_DIAG_INFO_SIZE      70

/** @brief Length of the CogPacker software version. */
#define COGPACKER_SW_VERSION_LENGTH 11U

#define COGPACKER_NUMBER_OF_SLOTS     (100 / CONFIG_COGONBUS_MESSAGE_CYCLE_TIME) // Number of slots for 100ms.
#define COGPACKER_LAST_SLOT           (COGPACKER_NUMBER_OF_SLOTS - 1)            // Zero indexed
#define COGPACKER_SECOND_TO_LAST_SLOT (COGPACKER_NUMBER_OF_SLOTS - 2)

#endif // COGPACKER_DEFINES_H

/**  @} */
