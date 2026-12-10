/**
 * @addtogroup CogPackerSwc
 * @{
 * @file CogPackerSwc.c
 * @brief This file contains the basic implementation of CogPacker interfaces.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

// Include declarations.
#include "CogPackerSwc.h"
#include "CogPackerSwcPriv.h"
#include "CogPackerSwcXcp.h"
#include "Rte_CogPackerSwc.h"
#include "CogPacker.h"
#include "CogPackerSignals_auto.h"
#include "CogOnBusDefines.h"
#include "CogPackerMacros.h"
#include <string.h>

// Set SW version for CogPacker.
ND_STATIC CHAR CogPackerSwVersion[COGPACKER_SW_VERSION_LENGTH] = {'C', 'P', '-', '1', '.', '0', ' ', ' ', ' ', ' ', '\0'};

ND_STATIC typeCogPackerSwcPriv CogPackerSwcPriv;

/**
 *  @public
 *  @brief The sender function for the integration layer.
 *
 *  The sender function for the integration layer.
 *
 *  @suit SUIT_CogPackerSwcPriv_WssSender()
 */
ND_STATIC void CogPackerSwcPriv_WssSender(void)
{
    Std_ReturnType Status;

    // Do not attempt to read any messages before the memory buffers are initialized,
    // i e before CogPacker has been initialized. If the packer task has not produced any data yet,
    // zero-set messages i e invalid data will be sent on the bus.

    if (CogPackerSwc_GetMainStateSender() == (UINT8) COGPACKER_STATE_EXEC)
    {
        CogPackerPubl_GetWssMsg();
        // Write to middleware.
        Status = CogPackerSwcPriv_WriteWssDataToRte(CogPackerPubl.BusMessage);
        if (Status == RTE_E_OK)
        {
            CogPackerSwcPriv.RTESendError = 0U;
        }
        else
        {
            CogPackerSwcPriv.RTESendError = 1U;
        }
    }
}

/**
 *  @public
 *  @brief The execute callback for the integration layer.
 *
 *  The execute callback for the integration layer.
 *
 *  @suit SUIT_CogPackerSwc_Execute()
 */

void CogPackerSwc_Execute(void)
{
    // First do a check if memory has been initialized.
    if (CogPackerSwc_IsMemoryInitialized() == 0U)
    {
        // Initialize the whole component.
        CogPackerSwcPriv_Initialize();
    }

    // Check (and update) the state machine
    CogPackerSwcPriv_CheckMainState();

    // Execute the CogPacker "Core" if we are in EXEC state.
    if (CogPackerSwc_GetMainStatePacker() == COGPACKER_STATE_EXEC)
    {
        CogPackerPubl_Execute();

        // Call the sender function
        CogPackerSwcPriv_WssSender();
    }

    // Copy data to the global XCP variable struct.
    // Note: if timing for sending or execution is changed, add better logic for when the XCP
    // variables are updated. To keep it simple for now, all are called at the same time.
    CogPackerSwcXcp_Update5msXcpVariables();
    CogPackerSwcXcp_Update10msXcpVariables();
    CogPackerSwcXcp_UpdateXcpVariables();
}


/**
 *  @public
 *  @brief UDS ReadDataByIdentifier interface for Diagnose Info.
 *
 *  UDS ReadDataByIdentifier interface for Diagnose Info.
 *  Read the data.
 *  @param[in]  OpStatus  Operation status.
 *  @param[out] Data Data read.
 *  @return          If the request was successfully performed.
 *
 *  @scit SCIT_CogPackerSwc_GetDiagInfo_ReadData()
 */
Std_ReturnType CogPackerSwc_GetDiagInfo_ReadData(Dcm_OpStatusType OpStatus, uint8* Data)
{
    if (OpStatus == (Dcm_OpStatusType) DCM_INITIAL)
    {
        CogPackerSwcPriv_GetDiagInfo(Data);
    }
    return (Std_ReturnType) RTE_E_OK;
}

/**
 *  @public
 *  @brief UDS ReadDataByIdentifier interface for Diagnose Info.
 *
 *  UDS ReadDataByIdentifier interface for Diagnose Info.
 *
 *  @param[in]  OpStatus  Operation status.
 *  @param[out] ErrorCode Error code.
 *  @return               If the request was successfully performed.
 *
 *  @scit SCIT_CogPackerSwc_GetDiagInfo_ConditionCheckRead()
 */
Std_ReturnType CogPackerSwc_GetDiagInfo_ConditionCheckRead(Dcm_OpStatusType OpStatus, Dcm_NegativeResponseCodeType* ErrorCode)
{
    UINT8 retVal = RTE_E_INVALID;
    if (OpStatus == (Dcm_OpStatusType) DCM_INITIAL)
    {
        if (CogPackerSwc_GetMainStatePacker() == COGPACKER_STATE_EXEC)
        {
            // OK.
            *ErrorCode = (Dcm_NegativeResponseCodeType) 0;
            retVal     = RTE_E_OK;
        }
        else
        {
            // Not OK.
            *ErrorCode = DCM_E_CONDITIONSNOTCORRECT;
        }
    }
    else
    {
        *ErrorCode = (Dcm_NegativeResponseCodeType) 0;
    }
    return (Std_ReturnType) retVal;
}

/**
 *  @public
 *  @brief UDS ReadDataByIdentifier interface for Diagnose Info.
 *
 *  UDS ReadDataByIdentifier interface for Diagnose Info.
 *  Read the data length.
 *
 *  @param[in]  OpStatus   Operation status.
 *  @param[out] DataLength Data length to read.
 *  @return                If the request was successfully performed.
 *
 *  @sut SUT_CogPackerSwc_GetDiagInfo_ReadDataLength()
 */
Std_ReturnType CogPackerSwc_GetDiagInfo_ReadDataLength(Dcm_OpStatusType OpStatus, uint16* DataLength)
{
    // OpStatus generated in RTE but not usd in the function.
    ND_VARIABLE_NOT_USED(OpStatus);
    *DataLength = CONFIG_COGONBUS_DIAG_INFO_SIZE;
    return (Std_ReturnType) RTE_E_OK;
}

/**
 *  @public
 *  @brief Get the main state of CogPacker SW-C packer task
 *
 *  Get the main state of CogPacker SW-C packer task
 *  @return                The main state.
 *
 *  @sut SUT_CogPackerSwc_GetMainStatePacker()
 */
UINT8 CogPackerSwc_GetMainStatePacker(void)
{
    return CogPackerSwcPriv.StatePacker;
}

/**
 *  @public
 *  @brief Get the main state of CogPacker SW-C sender task
 *
 *  Get the main state of CogPacker SW-C sender task
 *  @return                The main state.
 *
 *  @sut SUT_CogPackerSwc_GetMainStateSender()
 */
UINT8 CogPackerSwc_GetMainStateSender(void)
{
    return CogPackerSwcPriv.StateSender;
}

/**
 *  @public
 *  @brief Check if memory has been initialized.
 *
 *  Check if the memory buffers have been initialized.
 *  @return        Memory initialized
 *
 *  @sut SUT_CogPackerSwc_IsMemoryInitialized()
 */

UINT8 CogPackerSwc_IsMemoryInitialized(void)
{
    UINT8 retval = 0U;
    if (CogPackerSwcPriv.SafetyWord == SAFETYWORD)
    {
        retval = 1U;
    }
    return retval;
}

/**
 *  @public
 *  @brief Error status for last attempt to send over RTE.
 *
 *  Get the error status for last attempt to send over RTE.
 *
 *  @return        1 if last send failed.
 *
 *  @sut SUT_CogPackerSwc_GetRTESendError()
 */

UINT8 CogPackerSwc_GetRTESendError(void)
{
    return CogPackerSwcPriv.RTESendError;
}

/**
 *  @public
 *  @brief Initializes the pack state to UDS byte order.
 *
 *  Initializes the pack state to UDS byte order.
 *
 *  @param[in,out] State         Current pack state.
 *  @param[in]     BlockPtr      Pointer to block to pack/unpack.
 *
 *  @sut SUT_CogPackerSwcPriv_InitUdsPackState()
 */
ND_STATIC void CogPackerSwcPriv_InitUdsPackState(typeCogPackerUdsPackState* State, UINT8* BlockPtr)
{
    // Initialize the pack state.
    State->Ptr    = BlockPtr;
    State->Pos    = 0U;
    State->BitPos = 7U;
}

/**
 *  @public
 *  @brief Pack a single Value using InBits bits in the data, in UDS byte order.
 *
 *  Pack a single Value using InBits bits in the data, in UDS byte order.
 *
 *  @param[in,out] State         Current pack state.
 *  @param[in]     InValue       Value to pack.
 *  @param[in]     InBits        Number of bits to pack.
 *
 *  @sut SUT_CogPackerSwcPriv_PackUds()
 */
ND_STATIC void CogPackerSwcPriv_PackUds(typeCogPackerUdsPackState* State, const UINT32 InValue, const UINT8 InBits)
{
    // Local variables.
    UINT8 Done = 0U;
    UINT8 BitsToCopy;
    UINT8 StoreThis;
    UINT32 Value = InValue;
    UINT8 Bits   = InBits;

    while (Done == 0U)
    {
        BitsToCopy = State->BitPos + 1U;

        // If the byte holds enough bits, then stop!
        if (BitsToCopy >= Bits)
        {
            BitsToCopy = MIN(Bits, 8U);
            Done       = 1U;
        }

        if (BitsToCopy < ((UINT8) 8U))
        {
            // Mask out the highest BitsToCopy bits of Value.
            UINT32 StoreThisTmp = (UINT32) (1UL << BitsToCopy);

            StoreThisTmp -= (UINT32) 1U;
            StoreThisTmp &= Value >> (Bits - BitsToCopy);
            StoreThis = (UINT8) (StoreThisTmp << ((State->BitPos + 1U) - BitsToCopy));
        }
        else
        {
            StoreThis = ((UINT8) (Value >> (Bits - BitsToCopy)));
        }

        // Remove copied bits.
        if (Done == 0U)
        {
            UINT32 AlreadyCopiedBits = (UINT32) (1UL << BitsToCopy);
            AlreadyCopiedBits -= 1UL;
            Bits -= BitsToCopy;
            Value &= ~(AlreadyCopiedBits << Bits);
        }

        // If there already were some bits at Data[*Pos], then we need
        // to shift our bits to the right accordingly and blend with
        // the old data,
        // So that [OldData        ] becomes
        //         [OldData NewData]
        // Otherwise we should discard whatever is there.
        if (State->BitPos < 7U)
        {
            State->Ptr[State->Pos] |= StoreThis;
        }
        else
        {
            State->Ptr[State->Pos] = StoreThis;
        }

        // Update bit counters and positions.
        if ((BitsToCopy < ((UINT8) State->BitPos + 1U)) && (Done == ((UINT8) 1U)))
        {
            State->BitPos -= BitsToCopy;
        }
        else
        {
            State->BitPos = 7U;
            State->Pos += (UINT8) 1U;
        }
    }
}

/**
 *  @public
 *  @brief Get the diagnose info.
 *
 *  Get diagnose info.
 *
 *  @param[out] Data The diagnose info.
 *
 *  @sut SUT_CogPackerSwcPriv_GetDiagInfo()
 */
ND_STATIC void CogPackerSwcPriv_GetDiagInfo(UINT8 Data[])
{
    // CogPacker SW version : 11 bytes

    typeCogPackerUdsPackState State;
    UINT8 LoopVar;

    (void) memset(Data, 0, sizeof(CogPackerSwVersion));
    CogPackerSwcPriv_InitUdsPackState(&State, Data);

    for (LoopVar = 0U; LoopVar < COGPACKER_SW_VERSION_LENGTH; LoopVar++)
    {
        CogPackerSwcPriv_PackUds(&State, (UINT32) CogPackerSwVersion[LoopVar], 8U);
    }
}

/**
 *  @private
 *  @brief Initializes the CogPacker execution.
 *
 *  Initializes the CogPacker service.
 *
 *  @scit SCIT_CogPackerSwcPriv_Initialize()
 */
ND_STATIC void CogPackerSwcPriv_Initialize(void)
{
    (void) memset(&CogPackerSwcPriv, 0, sizeof(typeCogPackerSwcPriv));

    CogPackerPubl_Initialize();

    CogPackerSwcPriv_SetMemoryInitialized();
    CogPackerSwcPriv.RTESendError = 0U;
}

/**
 *  @private
 *  @brief Set memory to initialized.
 *
 *  Set memory buffers initialized.
 *
 *  @sut SUT_CogPackerSwcPriv_SetMemoryInitialized()
 */
ND_STATIC void CogPackerSwcPriv_SetMemoryInitialized(void)
{
    CogPackerSwcPriv.SafetyWord = (SAFETYWORD);
}

/**
 *  @private
 *  @brief Check the packer state machine.
 *
 *  Check the state machine.
 *
 *  @sut SUT_CogPackerSwcPriv_CheckMainState()
 */
ND_STATIC void CogPackerSwcPriv_CheckMainState(void)
{
    // Simple state machine, go from OFF to EXEC in one execution loop.

    switch (CogPackerSwc_GetMainStatePacker())
    {
        case COGPACKER_STATE_OFF:
            // From OFF it is possible to go to EXEC.
            if (COGPACKER_GET_SIGNAL_CPSIG_IGNITION_ON())
            {
                // Initialize the CogPacker
                CogPackerSwcPriv_Initialize();
                CogPackerSwcPriv_SetMainStatePacker((UINT8) COGPACKER_STATE_EXEC);
                CogPackerSwcPriv_SetMainStateSender((UINT8) COGPACKER_STATE_EXEC);
            }
            break;
        case COGPACKER_STATE_EXEC:
            // From EXEC it is possible to go to OFF.
            // For a fast Ignition off/Ignition On any old states and messages in buffers
            // will be cleared by the call to CogPackerSwcPriv_Initialize().
            if (!COGPACKER_GET_SIGNAL_CPSIG_IGNITION_ON())
            {
                CogPackerSwcPriv_SetMainStatePacker((UINT8) COGPACKER_STATE_OFF);
                CogPackerSwcPriv_SetMainStateSender((UINT8) COGPACKER_STATE_OFF);
            }
            break;
        default:
            // Not a recognized state. Do nothing.
            break;
    }
}

/**
 *  @private
 *  @brief Set the packer state.
 *
 *  Set the packer state.
 *
 * @param[in] State The state
 *
 *  @sut SUT_CogPackerSwcPriv_SetMainStatePacker()
 */

ND_STATIC void CogPackerSwcPriv_SetMainStatePacker(UINT8 State)
{
    CogPackerSwcPriv.StatePacker = State;
}

/**
 *  @private
 *  @brief Set the sender state.
 *
 *  Set the sender state.
 *
 *  @param[in] State    The state
 *
 *  @sut SUT_CogPackerSwcPriv_SetMainStateSender()
 */

ND_STATIC void CogPackerSwcPriv_SetMainStateSender(UINT8 State)
{
    CogPackerSwcPriv.StateSender = State;
}

ND_STATIC Std_ReturnType CogPackerSwcPriv_WriteWssDataToRte(const UINT8* Data)
{
    return Rte_Write_CogPackerSwc_WssMsg_WssMsgData(Data);
}

/** @}  */
