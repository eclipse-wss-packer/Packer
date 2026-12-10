/**
 *  @defgroup CogPacker CogPacker
 *  @{
 *  @brief CogPacker Core module
 *  @}
 */

/**
 * @addtogroup CogPacker
 * @{
 * @file CogPacker.h
 * @brief This file contains the public declarations of CogPacker core.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB, 2020-
 *
 */

// Declare the module as defined.
#if !defined(COGPACKER_H)
#define COGPACKER_H

// Include definitions from other modules.
#include "CogPackerMacros.h"
#include "CogOnBusDefines.h"
#include "CogPackerDefines.h"
#include "CogPackerSwc.h"


/**
 * @struct typeCogPackerPubl
 *  @brief  Definition of the public data structure of the CogPacker module.
 *
 *  Definition of the public data structure of the CogPacker module.
 */
typedef struct
{
    /**
     *  @brief The bus message to be sent.
     *
     *  The bus message to be sent.
     */
    UINT8 BusMessage[CONFIG_COGONBUS_MSG_SIZE];

    /**
     *  @brief The current execution status of CogPacker.
     *
     *  The current execution status of CogPacker.
     */
    BOOL ExecutionStatus;
} typeCogPackerPubl;

// Define CogPackerPubl.
extern typeCogPackerPubl CogPackerPubl;


/**
 * @struct typeCPVersionInfo
 *  @brief CogPacker version struct.
 *
 *  CogPacker version struct.
 */
typedef struct
{
    /**  @brief Software version.
     *
     * Software version.
     */
    CHAR SwVersion[COGPACKER_SW_VERSION_LENGTH];
} typeCPVersionInfo;

void CogPackerPubl_Initialize(void);
void CogPackerPubl_Execute(void);
void CogPackerPubl_GetWssMsg(void);

UINT8 CogPackerPubl_GetExecutionSlot(void);
UINT8 CogPackerPubl_GetSequenceCounter(void);
UINT8 CogPackerPubl_GetSensorError(void);
UINT8 CogPackerPubl_GetBufferError(void);
UINT8 CogPackerPubl_GetPackingShift(void);

UINT8 CogPackerPubl_GetWriteBufferIndex(void);
UINT8 CogPackerPubl_GetReadBufferIndex(void);

// To be able to read the buffers as XCP variables.
UINT8* CogPackerPubl_GetWheelCogBuffer(const UINT8 WheelIndex);
UINT8 CogPackerPubl_GetWheelCogBufferCounter(const UINT8 WheelIndex);



#endif // COGPACKER_H

/**  @} */
