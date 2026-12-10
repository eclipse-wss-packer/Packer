/**
 * @addtogroup CogPackerSwc
 * @{
 * @file CogPackerSwcPriv.h
 * @brief This file contains the basic private definitions of CogPacker interfaces.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

/* Declare the module as defined. */
#if !defined(COGPACKERSWCPRIV_H)
#define COGPACKERSWCPRIV_H

#include "CogPackerMacros.h"
#include <Std_Types.h>

/** @brief Struct defining the UDS pack state. */
typedef struct
{
    /** @brief Pointer to the data. */
    UINT8* Ptr;
    /** @brief Current position in the data. */
    UINT16 Pos;
    /** @brief Bit position in data. */
    UINT8 BitPos;
} typeCogPackerUdsPackState;

/**
 *  @struct typeCogPackerSwcPriv
 *  @brief  Definition of the private data structure of CogPackerSwc.
 */
typedef struct
{
    /** @brief Code word for extra safety, to verify that the Initialize function is called. */
    UINT32 SafetyWord;
    UINT8 StatePacker;
    UINT8 StateSender;
    /** @brief Number of times the sender task has been executed since last execution of the packer task */
    UINT8 CalledSender;
    /** @brief 1 if last attempt to send message over RTE failed */
    UINT8 RTESendError;
} typeCogPackerSwcPriv;


#define SAFETYWORD (0xDEADC0DEU)
#define SENDERINIT UINT8_MAX

ND_STATIC void CogPackerSwcPriv_InitUdsPackState(typeCogPackerUdsPackState* State, UINT8* BlockPtr);
ND_STATIC void CogPackerSwcPriv_PackUds(typeCogPackerUdsPackState* State, const UINT32 InValue, const UINT8 InBits);
ND_STATIC void CogPackerSwcPriv_GetDiagInfo(UINT8 Data[]);
ND_STATIC void CogPackerSwcPriv_WssSender(void);
ND_STATIC void CogPackerSwcPriv_Initialize(void);
ND_STATIC void CogPackerSwcPriv_SetMemoryInitialized(void);
ND_STATIC void CogPackerSwcPriv_CheckMainState(void);
ND_STATIC void CogPackerSwcPriv_SetMainStatePacker(UINT8 State);
ND_STATIC void CogPackerSwcPriv_SetMainStateSender(UINT8 State);
ND_STATIC Std_ReturnType CogPackerSwcPriv_WriteWssDataToRte(const UINT8* Data);

#endif /* !defined(COGPACKERSWCPRIV_H) */

/** @}  */
