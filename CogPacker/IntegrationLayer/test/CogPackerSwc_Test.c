#include <string.h>
#include "unity.h"

#include "CogPackerSwc.h"
#include "MockCogPackerSwc_Wrapper.h"

#include "CogPackerDefines.h"
#include "MockCogPacker.h"
#include "MockCogPackerPriv.h"
#include "CogPackerMacros.h"

#include "CogPackerRteImplementation.h"

#include "Rte_CogPackerSwc.h"


#include "MockCogPackerSwcXcp.h"

typeCogPackerPubl CogPackerPubl;
typeCogPackerPriv CogPackerPriv;

UINT32 UnpackUdsHelper(typeCogPackerUdsPackState* State, const UINT8 InBits);
static void CogPackerSwcPriv_InitUdsPackState_CallBack(typeCogPackerUdsPackState* State, UINT8* BlockPtr, int cmock_num_calls);
static void CogPackerSwcPriv_PackUds_CallBack(typeCogPackerUdsPackState* State, const UINT32 InValue, const UINT8 InBits,
                                              int cmock_num_calls);

void tearDown(void)
{
}

void setUp(void)
{
    memset(&CogPackerPriv, 0, sizeof(typeCogPackerPriv));
    memset(&CogPackerPubl, 0, sizeof(typeCogPackerPubl));
    memset(&CogPackerSwcPriv, 0, sizeof(typeCogPackerSwcPriv));
}

/* Helper functions */
UINT32 UnpackUdsHelper(typeCogPackerUdsPackState* State, const UINT8 InBits)
{
    // Local variables.
    INT8 Done = 0;
    UINT8 BitsToCopy;
    UINT8 ReadThis;
    UINT32 ReturnValue = 0UL;
    UINT8 Bits         = InBits;

    while (Done == 0)
    {
        BitsToCopy = State->BitPos + 1U;

        // If the byte holds enough bits, then stop!
        if (BitsToCopy >= Bits)
        {
            BitsToCopy = MIN(Bits, 8U);
            Done       = 1;
        }

        // Read the data from the input structure.
        ReadThis = State->Ptr[State->Pos];

        // If there was some other data at the end, then remove it.
        if (State->BitPos < ((UINT8) 7U))
        {
            ReadThis &= (UINT8) ((UINT8) (1U << (State->BitPos + 1U)) - ((UINT8) 1U));
        }

        // If there was some other data at the beginning, then remove it.
        if (BitsToCopy < (State->BitPos + 1U))
        {
            ReadThis >>= State->BitPos - BitsToCopy + 1U;
        }

        // Append the data to the beginning of ReturnValue.
        ReturnValue <<= BitsToCopy;
        ReturnValue |= ((UINT32) ReadThis);

        // Adjust the counters.
        Bits -= BitsToCopy;

        // Move forward if an entire byte is finished.
        if ((BitsToCopy < ((UINT8) State->BitPos + 1U)) && (Done == 1))
        {
            State->BitPos -= BitsToCopy;
        }
        else
        {
            State->BitPos = 7U;
            State->Pos += (UINT8) 1U;
        }
    }

    return ReturnValue;
}

static void CogPackerSwcPriv_InitUdsPackState_CallBack(typeCogPackerUdsPackState* State, UINT8* BlockPtr, int cmock_num_calls)
{
    // Call the real function.
    CogPackerSwcPriv_InitUdsPackState(State, BlockPtr);
}

static void CogPackerSwcPriv_PackUds_CallBack(typeCogPackerUdsPackState* State, const UINT32 InValue, const UINT8 InBits,
                                              int cmock_num_calls)
{
    // Call the real function.
    CogPackerSwcPriv_PackUds(State, InValue, InBits);
}

void SUIT_CogPackerSwcPriv_WssSender(void)
{
    // A. State == COGPACKER_STATE_OFF.

    WrapCogPackerSwc_GetMainStateSender_ExpectAndReturn(COGPACKER_STATE_OFF);

    // Execute
    CogPackerSwcPriv_WssSender();

    // B. State == COGPACKER_STATE_EXEC

    CogPackerSwcPriv.RTESendError = 2U; // Not a valid state.

    WrapCogPackerSwc_GetMainStateSender_ExpectAndReturn(COGPACKER_STATE_EXEC);
    CogPackerPubl_GetWssMsg_Expect();
    WrapCogPackerSwcPriv_WriteWssDataToRte_ExpectAndReturn(CogPackerPubl.BusMessage, RTE_E_OK);

    // Execute
    CogPackerSwcPriv_WssSender();

    // Test
    TEST_ASSERT_EQUAL_UINT8(0U, CogPackerSwcPriv.RTESendError);

    // C. State == COGPACKER_STATE_EXEC

    CogPackerSwcPriv.RTESendError = 2U; // Not a valid state.

    WrapCogPackerSwc_GetMainStateSender_ExpectAndReturn(COGPACKER_STATE_EXEC);
    CogPackerPubl_GetWssMsg_Expect();
    WrapCogPackerSwcPriv_WriteWssDataToRte_ExpectAndReturn(CogPackerPubl.BusMessage, RTE_E_INVALID);

    // Execute
    CogPackerSwcPriv_WssSender();

    // Test
    TEST_ASSERT_EQUAL_UINT8(1U, CogPackerSwcPriv.RTESendError);
}

void SUIT_CogPackerSwc_Execute(void)
{
    // A. Memory not initialized and State == COGPACKER_STATE_OFF.

    // If memory is not initialized, expect a call to CogPackerSwcPriv_Initialize().
    WrapCogPackerSwc_IsMemoryInitialized_ExpectAndReturn(0U);

    WrapCogPackerSwcPriv_Initialize_Expect();

    WrapCogPackerSwcPriv_CheckMainState_Expect(); // Always check main state.

    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_OFF);

    // Always update XCP variables.
    CogPackerSwcXcp_Update5msXcpVariables_Expect();
    CogPackerSwcXcp_Update10msXcpVariables_Expect();
    CogPackerSwcXcp_UpdateXcpVariables_Expect();
    // Execute
    CogPackerSwc_Execute();

    // B.1. Memory initializd and State == COGPACKER_STATE_EXEC. Sender not yet called.

    WrapCogPackerSwc_IsMemoryInitialized_ExpectAndReturn(1U);

    WrapCogPackerSwcPriv_CheckMainState_Expect(); // Always check main state.

    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_EXEC);

    CogPackerPubl_Execute_Expect();

    WrapCogPackerSwcPriv_WssSender_Expect();

    // Always update XCP variables.
    CogPackerSwcXcp_Update5msXcpVariables_Expect();
    CogPackerSwcXcp_Update10msXcpVariables_Expect();
    CogPackerSwcXcp_UpdateXcpVariables_Expect();

    // Execute
    CogPackerSwc_Execute();
}

void SCIT_CogPackerSwcDebug_Initialize(void)
{
    WrapCogPackerSwcPriv_Initialize_Ignore();

    // Execute
    CogPackerSwcDebug_Initialize();
}

void SUT_CogPackerSwcPriv_PackUds(void)
{
    UINT8 LoopIndex;
    UINT8 buffer[32];
    typeCogPackerUdsPackState State;

    UINT8 valueToPack[]    = {1, 3, 4, 5, 8, 10, 255, 255, 255, 255, 255};
    UINT8 bitsToPack[]     = {1, 2, 3, 3, 4, 4, 8, 7, 6, 5, 4};
    UINT8 expectedUnpack[] = {1, 3, 4, 5, 8, 10, 255, 127, 63, 31, 15};

    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_InitUdsPackState(&State, buffer);

    // Loop over various variable sizes.
    for (LoopIndex = 0; LoopIndex < sizeof(valueToPack); LoopIndex++)
    {
        CogPackerSwcPriv_PackUds(&State, valueToPack[LoopIndex], bitsToPack[LoopIndex]);
    }

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);

    for (LoopIndex = 0; LoopIndex < sizeof(valueToPack); LoopIndex++)
    {
        TEST_ASSERT_MESSAGE(expectedUnpack[LoopIndex] == UnpackUdsHelper(&State, bitsToPack[LoopIndex]),
                            "CogPackerSwc UDS NOT Properly unpacked!");
    }

    // Test various configurations of packing order.
    // A. Less than 1 byte to pack with ones.
    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x0FU, 1U);
    TEST_ASSERT_EQUAL_MESSAGE(0x80, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x0FU, 4U);
    TEST_ASSERT_EQUAL_MESSAGE(0xF0, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x0FU, 8U);
    TEST_ASSERT_EQUAL_MESSAGE(0x0F, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x00U, 4U);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x0FU, 4U);
    TEST_ASSERT_EQUAL_MESSAGE(0x0F, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x00U, 4U);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x0FU, 8U);
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xF0, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x00U, 4U);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0x0FU, 6U);
    TEST_ASSERT_EQUAL_MESSAGE(0x03, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xC0, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    // B. 1 byte to pack with ones.
    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFU, 1U);
    TEST_ASSERT_EQUAL_MESSAGE(0x80, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFU, 8U);
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFU, 12U);
    TEST_ASSERT_EQUAL_MESSAGE(0x0F, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xF0, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFU, 16U);
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[2], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    // C. More than 1 byte to pack with ones.
    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFFFU, 1U);
    TEST_ASSERT_EQUAL_MESSAGE(0x80, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFFFU, 8U);
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFFFU, 12U);
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xF0, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFFFU, 16U);
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[2], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFFFU, 20U);
    TEST_ASSERT_EQUAL_MESSAGE(0x0F, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xF0, buffer[2], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[3], "CogPackerSwcPriv_PackUds NOT packing correctly!");

    CogPackerSwcPriv_InitUdsPackState(&State, buffer);
    (void) memset(buffer, 0U, 32);
    CogPackerSwcPriv_PackUds(&State, (UINT32) 0xFFFFU, 32U);
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[0], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[1], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[2], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0xFF, buffer[3], "CogPackerSwcPriv_PackUds NOT packing correctly!");
    TEST_ASSERT_EQUAL_MESSAGE(0x00, buffer[4], "CogPackerSwcPriv_PackUds NOT packing correctly!");
}

void SUT_CogPackerSwcPriv_GetDiagInfo(void)
{
    UINT8 LoopIndex;
    UINT8 data[COGPACKER_SW_VERSION_LENGTH];

    WrapCogPackerSwcPriv_InitUdsPackState_StubWithCallback(&CogPackerSwcPriv_InitUdsPackState_CallBack);
    for (LoopIndex = 0; LoopIndex < COGPACKER_SW_VERSION_LENGTH; LoopIndex++)
    {
        WrapCogPackerSwcPriv_PackUds_StubWithCallback(&CogPackerSwcPriv_PackUds_CallBack);
    }

    CogPackerSwcPriv_GetDiagInfo(data);

    TEST_ASSERT_EQUAL_UINT8(67U, data[0U]); // "C" in ASCII
    TEST_ASSERT_EQUAL_UINT8(80U, data[1U]); // "P" in ASCII
    TEST_ASSERT_EQUAL_UINT8(45U, data[2U]); // "-" in ASCII
    TEST_ASSERT_EQUAL_UINT8(49U, data[3U]); // "1" in ASCII
    TEST_ASSERT_EQUAL_UINT8(46U, data[4U]); // "." in ASCII
    TEST_ASSERT_EQUAL_UINT8(48U, data[5U]); // "0" in ASCII
    TEST_ASSERT_EQUAL_UINT8(32U, data[6U]); // " " in ASCII
    TEST_ASSERT_EQUAL_UINT8(32U, data[7U]); // " " in ASCII
    TEST_ASSERT_EQUAL_UINT8(32U, data[8U]); // " " in ASCII
    TEST_ASSERT_EQUAL_UINT8(32U, data[9U]); // " " in ASCII
    TEST_ASSERT_EQUAL_UINT8(0U, data[10U]); // NULL termination
}

void SCIT_CogPackerSwcPriv_Initialize(void)
{
    CogPackerSwcPriv.RTESendError = 2U;

    CogPackerPubl_Initialize_Expect();

    WrapCogPackerSwcPriv_SetMemoryInitialized_Expect();

    // Execute
    CogPackerSwcPriv_Initialize();

    TEST_ASSERT_EQUAL_UINT8(0U, CogPackerSwcPriv.RTESendError);
}

void SCIT_CogPackerSwc_GetDiagInfo_ReadData(void)
{
    Dcm_OpStatusType OpStatus;
    Std_ReturnType ReturnValue;
    UINT8 Data;

    // A. OpStatus == DCM_INITIAL
    OpStatus = DCM_INITIAL;

    WrapCogPackerSwcPriv_GetDiagInfo_Expect(&Data);

    // Execute
    ReturnValue = CogPackerSwc_GetDiagInfo_ReadData(OpStatus, &Data);

    // Test
    TEST_ASSERT_EQUAL((Std_ReturnType) RTE_E_OK, ReturnValue);

    // B. OpStatus != DCM_INITIAL
    OpStatus = DCM_PENDING;

    // Execute
    ReturnValue = CogPackerSwc_GetDiagInfo_ReadData(OpStatus, &Data);

    // Test
    TEST_ASSERT_EQUAL((Std_ReturnType) RTE_E_OK, ReturnValue);
}

void SCIT_CogPackerSwc_GetDiagInfo_ConditionCheckRead(void)
{
    Dcm_NegativeResponseCodeType ErrorCode;
    Dcm_OpStatusType OpStatus;
    Std_ReturnType ReturnValue;

    // A. OpStatus == DCM_INITIAL, StatePacker == COGPACKER_STATE_EXEC
    OpStatus = (Dcm_OpStatusType) DCM_INITIAL;
    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_EXEC);

    // Execute
    ReturnValue = CogPackerSwc_GetDiagInfo_ConditionCheckRead(OpStatus, &ErrorCode);

    // Test
    TEST_ASSERT_EQUAL(RTE_E_OK, ReturnValue);
    TEST_ASSERT_EQUAL((Dcm_NegativeResponseCodeType) 0, ErrorCode);

    // B. Check Read Data not ok.
    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_OFF);

    // Execute
    ReturnValue = CogPackerSwc_GetDiagInfo_ConditionCheckRead(OpStatus, &ErrorCode);

    // Test
    TEST_ASSERT_EQUAL(RTE_E_INVALID, ReturnValue);
    TEST_ASSERT_EQUAL((Dcm_NegativeResponseCodeType) DCM_E_CONDITIONSNOTCORRECT, ErrorCode);

    // C. Check OpStatus != DCM_INITIAL
    OpStatus = (Dcm_OpStatusType) DCM_PENDING;

    // Execute
    ReturnValue = CogPackerSwc_GetDiagInfo_ConditionCheckRead(OpStatus, &ErrorCode);

    // Test
    TEST_ASSERT_EQUAL(RTE_E_INVALID, ReturnValue);
    TEST_ASSERT_EQUAL((Dcm_NegativeResponseCodeType) 0, ErrorCode);
}

void SUT_CogPackerSwc_GetDiagInfo_ReadDataLength(void)
{
    uint16 DidLength;
    Dcm_OpStatusType OpStatus = 0;

    TEST_ASSERT_EQUAL(RTE_E_OK, CogPackerSwc_GetDiagInfo_ReadDataLength(OpStatus, &DidLength));
    TEST_ASSERT_EQUAL((uint16) CONFIG_COGONBUS_DIAG_INFO_SIZE, DidLength);
}

void SUT_CogPackerSwc_GetMainStatePacker(void)
{
    CogPackerSwcPriv.StatePacker = (UINT8) COGPACKER_STATE_EXEC;

    TEST_ASSERT_EQUAL_UINT8((UINT8) COGPACKER_STATE_EXEC, CogPackerSwc_GetMainStatePacker());
}

void SUT_CogPackerSwc_GetMainStateSender(void)
{
    CogPackerSwcPriv.StateSender = (UINT8) COGPACKER_STATE_EXEC;

    TEST_ASSERT_EQUAL_UINT8((UINT8) COGPACKER_STATE_EXEC, CogPackerSwc_GetMainStateSender());
}

void SUT_CogPackerSwc_IsMemoryInitialized(void)
{
    CogPackerSwcPriv.SafetyWord = SAFETYWORD;

    TEST_ASSERT_TRUE(CogPackerSwc_IsMemoryInitialized());

    CogPackerSwcPriv.SafetyWord = 0;

    TEST_ASSERT_FALSE(CogPackerSwc_IsMemoryInitialized());
}

void SUT_CogPackerSwc_GetRTESendError(void)
{
    CogPackerSwcPriv.RTESendError = 1U;

    TEST_ASSERT_EQUAL_MESSAGE(1U, CogPackerSwc_GetRTESendError(), "CogPackerSwc_GetRTESendError returned wrong state!");
}

void SUT_CogPackerSwcPriv_SetMemoryInitialized(void)
{
    CogPackerSwcPriv.SafetyWord = 0;

    CogPackerSwcPriv_SetMemoryInitialized();

    TEST_ASSERT_EQUAL_MESSAGE(SAFETYWORD, CogPackerSwcPriv.SafetyWord, "CogPackerSwcPriv_SetMemoryInitialized failed!");
}

void SCIT_CogPackerSwcPriv_CheckMainState(void)
{
    // A. StatePacker == COGPACKER_STATE_OFF, ignition is off.

    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_OFF);

    Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv->value = 0U;

    // Execute
    CogPackerSwcPriv_CheckMainState();

    // B. StatePacker == COGPACKER_STATE_OFF, ignition is off.

    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_OFF);

    Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv->value = 1U;

    WrapCogPackerSwcPriv_Initialize_Expect();
    WrapCogPackerSwcPriv_SetMainStatePacker_Expect((UINT8) COGPACKER_STATE_EXEC);
    WrapCogPackerSwcPriv_SetMainStateSender_Expect((UINT8) COGPACKER_STATE_EXEC);

    // Execute
    CogPackerSwcPriv_CheckMainState();

    // C. StatePacker == COGPACKER_STATE_ON, ignition is on.

    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_EXEC);

    Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv->value = 1U;

    // Execute
    CogPackerSwcPriv_CheckMainState();

    // D. StatePacker == COGPACKER_STATE_ON, ignition is off.

    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(COGPACKER_STATE_EXEC);

    Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv->value = 0U;

    WrapCogPackerSwcPriv_SetMainStatePacker_Expect((UINT8) COGPACKER_STATE_OFF);
    WrapCogPackerSwcPriv_SetMainStateSender_Expect((UINT8) COGPACKER_STATE_OFF);

    // Execute
    CogPackerSwcPriv_CheckMainState();

    // E. StatePacker == UINT8_MAX, invalid

    WrapCogPackerSwc_GetMainStatePacker_ExpectAndReturn(UINT8_MAX);

    // Execute
    CogPackerSwcPriv_CheckMainState();
}

void SUT_CogPackerSwcPriv_SetMainStatePacker(void)
{
    CogPackerSwcPriv.StatePacker = (UINT8) COGPACKER_STATE_EXEC;

    CogPackerSwcPriv_SetMainStatePacker((UINT8) COGPACKER_STATE_OFF);

    TEST_ASSERT_EQUAL_MESSAGE((UINT8) COGPACKER_STATE_OFF, CogPackerSwcPriv.StatePacker,
                              "CogPackerSwcPriv_SetMainStatePacker incorrect!");
}

void SUT_CogPackerSwcPriv_SetMainStateSender(void)
{
    CogPackerSwcPriv.StateSender = (UINT8) COGPACKER_STATE_OFF;

    CogPackerSwcPriv_SetMainStateSender((UINT8) COGPACKER_STATE_EXEC);

    TEST_ASSERT_EQUAL_MESSAGE((UINT8) COGPACKER_STATE_EXEC, CogPackerSwcPriv.StateSender,
                              "CogPackerSwcPriv_SetMainStateSender incorrect!");
}

void SUT_CogPackerSwc_WriteDataToRte(void)
{
    // For code coverage
    CogPackerSwcPriv_WriteWssDataToRte(CogPackerPubl.BusMessage);
}
