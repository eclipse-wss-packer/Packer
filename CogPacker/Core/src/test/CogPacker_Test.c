#include <string.h>
#include <stdlib.h>

#include "unity.h"

#include "CogPackerMacros.h"
#include "CogOnBusDefines.h"
#include "CogPacker.h"
#include "MockCogPacker_Wrapper.h"
#include "CogPackerConfigTranslator_auto.h"

#include "MockCogPackerSwc.h"
#include "MockCogPackerSwcXcp.h"
#include "CogPackerRteImplementation.h"

INT32 SafeRandINT32(INT32 LowerBound, INT32 UpperBound);
UINT32 UnpackHelper(typeCogPackerPackState* State, const UINT8 InBits);

void tearDown(void)
{
}

void setUp(void)
{
    memset(&CogPackerPriv, 0, sizeof(typeCogPackerPriv));
    memset(&CogPackerPubl, 0, sizeof(typeCogPackerPubl));
}

/* Helper functions */
INT32 SafeRandINT32(INT32 LowerBound, INT32 UpperBound)
{
    double RandNumber = ((double) rand()) / ((double) RAND_MAX);
    RandNumber *= (((double) UpperBound) - ((double) LowerBound));
    RandNumber += ((double) LowerBound);
    return ((INT32) RandNumber);
}

UINT32 UnpackHelper(typeCogPackerPackState* State, const UINT8 InBits)
{
    // Local variables.
    INT8 Done = 0;
    UINT8 BitsToCopy;
    UINT8 ReadThis;
    UINT8 BitsCopied   = 0U;
    UINT32 ReturnValue = 0UL;
    UINT8 Bits         = InBits;

    while (Done == 0)
    {
        BitsToCopy = (UINT8) (((UINT8) 8U) - State->BitPos);

        // If the byte holds enough bits, then stop!
        if (BitsToCopy >= Bits)
        {
            BitsToCopy = Bits;
            Done       = 1;
        }

        // Read the data from the input structure.
        ReadThis = State->Ptr[State->Pos];

        // If there was some other data at the beginning, then remove it.
        if (State->BitPos > ((UINT8) 0U))
        {
            ReadThis >>= State->BitPos;
        }

        // If there was some other data at the end, then remove it.
        if (BitsToCopy == Bits)
        {
            ReadThis &= (UINT8) ((UINT8) (1U << BitsToCopy) - ((UINT8) 1U));
        }

        // Append the data to the end of ReturnValue.
        ReturnValue |= ((UINT32) ReadThis) << BitsCopied;

        // Adjust the counters.
        BitsCopied += BitsToCopy;
        Bits -= BitsToCopy;

        // Move forward if an entire byte is finished.
        if ((BitsToCopy < ((UINT8) 8U)) && (Done == 1))
        {
            State->BitPos += BitsToCopy;
        }
        else
        {
            State->BitPos = 0U;
            State->Pos += (UINT8) 1U;
        }
    }

    return ReturnValue;
}

void SUIT_CogPackerPubl_Execute(void)
{
    UINT8 WheelIndex;

    // A. CogPackerPriv.ExecutionSlot = COGPACKER_LAST_SLOT from previous cycle.
    // Should be reset to 0, cogs processed and packing done.
    CogPackerPriv.ExecutionSlot = COGPACKER_LAST_SLOT;

    WrapCogPackerPriv_ProcessCogsFromRte_Expect();
    WrapCogPackerPriv_PackTicsInPart_Expect();

    // Execute
    CogPackerPubl_Execute();

    // Test
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.ExecutionSlot,
                                    "CogPackerPriv.ExecutionSlot not reset to zero after last slot.");

    // B. CogPackerPriv.ExecutionSlot = COGPACKER_SECOND_TO_LAST_SLOT - 1 from previous cycle. Should be incremented to
    // COGPACKER_SECOND_TO_LAST_SLOT, header packed, buffer switched and sequence counter reset.
    CogPackerPriv.ExecutionSlot   = COGPACKER_SECOND_TO_LAST_SLOT - 1U;
    CogPackerPriv.SequenceCounter = COGONBUS_MSGS_PER_100_MS;

    WrapCogPackerPriv_ProcessCogsFromRte_Expect();
    WrapCogPackerPriv_PackTicsInPart_Expect();

    WrapCogPackerPriv_PackHeader_Expect();

    WrapCogPackerPriv_SwitchBuffers_Expect();

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        WrapCogPackerPriv_MoveCogBufferPointer_Expect(WheelIndex);
    }

    // Execute
    CogPackerPubl_Execute();

    // Test
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(COGPACKER_SECOND_TO_LAST_SLOT, CogPackerPriv.ExecutionSlot,
                                    "CogPackerPriv.ExecutionSlot not incremented to COGPACKER_SECOND_TO_LAST_SLOT.");
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(0, CogPackerPriv.SequenceCounter, "CogPackerPriv.SequenceCounter not reset.");

    // C. CogPackerPriv.ExecutionSlot = COGPACKER_SECOND_TO_LAST_SLOT from previous cycle. Should be incremented to
    // COGPACKER_LAST_SLOT. Buffer could not be flooded.
    CogPackerPriv.ExecutionSlot = COGPACKER_SECOND_TO_LAST_SLOT;

    WrapCogPackerPriv_LockCounters_Expect();
    WrapCogPackerPriv_LockErrors_Expect();
    WrapCogPackerPriv_CalculatePackingParameters_Expect();
    WrapCogPackerPriv_InitPackStates_Expect();
    WrapCogPackerPriv_PackLeadingTics_Expect();
    WrapCogPackerPriv_PackTicsInPart_Expect();
    WrapCogPackerPriv_BufferFlooded_ExpectAndReturn(0U);

    // Execute
    CogPackerPubl_Execute();

    // Test
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(COGPACKER_LAST_SLOT, CogPackerPriv.ExecutionSlot,
                                    "CogPackerPriv.ExecutionSlot not incremented to COGPACKER_LAST_SLOT.");
    TEST_ASSERT_NOT_EQUAL_UINT8_MESSAGE(CogPackerPriv.TicsPerSlot[1U], ND_MAX_NOC,
                                        "CogPackerPriv.TicsPerSlot[1U] set to ND_MAX_NOC faulty.");

    // D. CogPackerPriv.ExecutionSlot = COGPACKER_SECOND_TO_LAST_SLOT from previous cycle. Should be incremented to
    // COGPACKER_LAST_SLOT. Buffer could be flooded.
    CogPackerPriv.ExecutionSlot = COGPACKER_SECOND_TO_LAST_SLOT;

    WrapCogPackerPriv_LockCounters_Expect();
    WrapCogPackerPriv_LockErrors_Expect();
    WrapCogPackerPriv_CalculatePackingParameters_Expect();
    WrapCogPackerPriv_InitPackStates_Expect();
    WrapCogPackerPriv_PackLeadingTics_Expect();
    WrapCogPackerPriv_PackTicsInPart_Expect();
    WrapCogPackerPriv_BufferFlooded_ExpectAndReturn(1U);

    // Execute
    CogPackerPubl_Execute();

    // Test
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(CogPackerPriv.TicsPerSlot[1U], ND_MAX_NOC,
                                    "CogPackerPriv.TicsPerSlot[1U] not set to ND_MAX_NOC.");

}

void SUT_CogPackerPriv_InitPackState(void)
{
    typeCogPackerPackState State;
    UINT8 Buffer[3U];

    State.Ptr    = NULL;
    State.Pos    = 1U;
    State.BitPos = 1U;

    CogPackerPriv_InitPackState(&State, Buffer);
    TEST_ASSERT_EQUAL(Buffer, State.Ptr);
    TEST_ASSERT_EQUAL(0U, State.Pos);
    TEST_ASSERT_EQUAL(0U, State.BitPos);
}

void SUT_CogPackerPriv_InitPackStateWithOffset(void)
{
    typeCogPackerPackState State;
    UINT8 Buffer[3U];
    UINT8 Bytes;
    UINT8 Bits;

    for (Bits = 0U; Bits < 8U; Bits++)
    {
        for (Bytes = 0U; Bytes < 3U; Bytes++)
        {
            UINT16 TotalBits = Bytes * 8 + Bits;
            CogPackerPriv_InitPackStateWithOffset(&State, Buffer, TotalBits);
            TEST_ASSERT_EQUAL(Bytes, State.Pos);
            TEST_ASSERT_EQUAL(Bits, State.BitPos);
        }
    }
}

void SUT_CogPackerPriv_Pack(void)
{
    // Local variables and test vectors.
    UINT8 LoopIndex;
    UINT8 buffer[32];
    typeCogPackerPackState State;

    UINT8 valuesToPack[]           = {1, 3, 4, 5, 8, 10, 255, 255, 255, 255, 255};
    UINT8 bitsToPack[]             = {1, 2, 3, 3, 4, 4, 8, 7, 6, 5, 4};
    UINT8 expectedUnpackedValues[] = {1, 3, 4, 5, 8, 10, 255, 127, 63, 31, 15};

    (void) memset(buffer, 0U, 32);

    CogPackerPriv_InitPackState(&State, buffer);

    // Loop over various variable sizes.
    for (LoopIndex = 0U; LoopIndex < sizeof(valuesToPack); LoopIndex++)
    {
        CogPackerPriv_Pack(&State, valuesToPack[LoopIndex], bitsToPack[LoopIndex]);
    }

    CogPackerPriv_InitPackState(&State, buffer);

    for (LoopIndex = 0U; LoopIndex < sizeof(valuesToPack); LoopIndex++)
    {
        TEST_ASSERT_EQUAL(expectedUnpackedValues[LoopIndex], UnpackHelper(&State, bitsToPack[LoopIndex]));
    }

    // Pack one whole byte.
    (void) memset(buffer, 0U, 32);
    CogPackerPriv_InitPackState(&State, buffer);
    State.BitPos = 0U;

    CogPackerPriv_Pack(&State, 255, 8);

    CogPackerPriv_InitPackState(&State, buffer);

    TEST_ASSERT_EQUAL(255, UnpackHelper(&State, 8));
}

void SUT_CogPackerPriv_Pack_With_Existing_Data_in_Buffer(void)
{
    typeCogPackerPackState State;
    UINT8 Buffer[2U];

    (void) memset(Buffer, 0U, sizeof(Buffer));

    // A. Preserve the high bits. [OldData NewData]
    CogPackerPriv_InitPackState(&State, Buffer);
    Buffer[0] = 0b11111000;
    CogPackerPriv_Pack(&State, 0b111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b11111111, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 3-7!");

    CogPackerPriv_InitPackState(&State, Buffer);
    Buffer[0] = 0b00000000;
    CogPackerPriv_Pack(&State, 0b111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b00000111, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 3-7!");

    CogPackerPriv_InitPackState(&State, Buffer);
    Buffer[0] = 0b10101010;
    CogPackerPriv_Pack(&State, 0b111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b10101111, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 3-7!");

    // B. Preserve the low bits. [NewData OldData]
    CogPackerPriv_InitPackState(&State, Buffer);
    State.BitPos = 5U;
    Buffer[0]    = 0b00011111;
    CogPackerPriv_Pack(&State, 0b111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b11111111, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 0-4!");

    CogPackerPriv_InitPackState(&State, Buffer);
    State.BitPos = 5U;
    Buffer[0]    = 0b00000000;
    CogPackerPriv_Pack(&State, 0b111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b11100000, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 0-4!");

    CogPackerPriv_InitPackState(&State, Buffer);
    State.BitPos = 5U;
    Buffer[0]    = 0b10101010;
    CogPackerPriv_Pack(&State, 0b0111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b11101010, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 0-4!");

    // C. Preserve both the low and high bits. [OldData NewData OldData]
    CogPackerPriv_InitPackState(&State, Buffer);
    State.BitPos = 3U;
    Buffer[0]    = 0b11000111;
    CogPackerPriv_Pack(&State, 0b111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b11111111, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 3-5!");

    CogPackerPriv_InitPackState(&State, Buffer);
    State.BitPos = 3U;
    Buffer[0]    = 0b00000000;
    CogPackerPriv_Pack(&State, 0b111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b00111000, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 3-5!");

    CogPackerPriv_InitPackState(&State, Buffer);
    State.BitPos = 3U;
    Buffer[0]    = 0b10101010;
    CogPackerPriv_Pack(&State, 0b0111, 3);
    TEST_ASSERT_EQUAL_MESSAGE(0b10111010, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 3-5!");

    // D. Correct behavoiur when packing over many bytes.
    CogPackerPriv_InitPackState(&State, Buffer);
    State.BitPos = 6U;
    Buffer[0]    = 0b10101010;
    Buffer[1]    = 0b10101010;
    CogPackerPriv_Pack(&State, 0b01111, 4);
    TEST_ASSERT_EQUAL_MESSAGE(0b11101010, Buffer[0], "CogPackerPriv_Pack NOT preserving existing data in bits 0-5!");
    TEST_ASSERT_EQUAL_MESSAGE(0b10101011, Buffer[1], "CogPackerPriv_Pack NOT preserving existing data in byte 1 bits 2-7!");
}

void SUT_CogPackerPriv_DownShift16(void)
{
    UINT32 Xe;
    UINT32 X = 0x80000000;
    INT8 Shift;
    INT8 ExpShift;

    for (ExpShift = 16; ExpShift >= 0; ExpShift--, X >>= 1)
    {
        Xe    = X;
        Shift = CogPackerPriv_DownShift16(&Xe);
        TEST_ASSERT_EQUAL_MESSAGE((INT32) ExpShift, (INT32) Shift, "CogPackerPriv_DownShift16 shifted incorrectly.\n");
        TEST_ASSERT_EQUAL_MESSAGE((UINT32) 0x00008000, Xe, "CogPackerPriv_DownShift16 shifted incorrectly.\n");
    }
    for (ExpShift = 16; ExpShift <= 16; ExpShift++, X >>= 1)
    {
        Xe    = X;
        Shift = CogPackerPriv_DownShift16(&Xe);
        TEST_ASSERT_EQUAL_MESSAGE((INT32) 0, (INT32) Shift, "CogPackerPriv_DownShift16 shifted incorrectly.\n");
        TEST_ASSERT_EQUAL_MESSAGE(X, Xe, "CogPackerPriv_DownShift16 shifted incorrectly.\n");
    }
}

void SUT_CogPackerPriv_UpShiftMax16(void)
{
    UINT16 Xe;
    UINT16 X = 1;
    INT8 Shift;
    INT8 ExpShift;

    for (ExpShift = 15; ExpShift >= 0; ExpShift--, X <<= 1)
    {
        Xe    = X;
        Shift = CogPackerPriv_UpShiftMax16(&Xe);
        TEST_ASSERT_EQUAL_MESSAGE((INT32) ExpShift, (INT32) Shift, "CogPackerPriv_UpShiftMax16 shifted incorrectly.\n");
        TEST_ASSERT_EQUAL_MESSAGE((UINT16) 0x8000, Xe, "CogPackerPriv_UpShiftMax16 shifted incorrectly.\n");
    }
}

void SUT_CogPackerPriv_GetBits(void)
{
    UINT32 X;
    INT32 Y;
    UINT8 N;

    Y = 0;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(16U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(0U, N, "CogPackerPriv_GetBits incorrect.\n");

    Y = 1;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(15U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(1U, N, "CogPackerPriv_GetBits incorrect.\n");

    Y = -1;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(15U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(1U, N, "CogPackerPriv_GetBits incorrect.\n");

    X = (1U << 8U) - 1U;
    Y = (INT32) X;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(8U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(8U, N, "CogPackerPriv_GetBits incorrect.\n");
    Y = -Y;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(8U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(8U, N, "CogPackerPriv_GetBits incorrect.\n");

    X = 1U << 8U;
    Y = (INT32) X;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(7U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(9U, N, "CogPackerPriv_GetBits incorrect.\n");
    Y = -Y;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(7U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(9U, N, "CogPackerPriv_GetBits incorrect.\n");

    X = (1U << 16U) - 1U;
    Y = (INT32) X;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(0U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(16U, N, "CogPackerPriv_GetBits incorrect.\n");
    Y = -Y;
    WrapCogPackerPriv_UpShiftMax16_ExpectAnyArgsAndReturn(0U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(16U, N, "CogPackerPriv_GetBits incorrect.\n");

    X = (1U << 24U) - 1U;
    Y = (INT32) X;
    WrapCogPackerPriv_DownShift16_ExpectAnyArgsAndReturn(8U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(24U, N, "CogPackerPriv_GetBits incorrect.\n");
    Y = -Y;
    WrapCogPackerPriv_DownShift16_ExpectAnyArgsAndReturn(8U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(24U, N, "CogPackerPriv_GetBits incorrect.\n");

    X = 1U << 24U;
    Y = (INT32) X;
    WrapCogPackerPriv_DownShift16_ExpectAnyArgsAndReturn(9U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(25U, N, "CogPackerPriv_GetBits incorrect.\n");
    Y = -Y;
    WrapCogPackerPriv_DownShift16_ExpectAnyArgsAndReturn(9U);
    N = CogPackerPriv_GetBits(Y);
    TEST_ASSERT_EQUAL_MESSAGE(25U, N, "CogPackerPriv_GetBits incorrect.\n");
}

void SUT_CogPackerPriv_IncrementCircularBufferPointer(void)
{
    UINT16 BufferSize;
    UINT16 Pointer;

    // Test with shortest possible buffer (size 1).
    // Result should point at first element after pointer update.
    BufferSize = 1U;
    Pointer    = 0U;
    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv_IncrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer with buffer size = 1.");

    // Test with largest possible buffer (size UINT16_MAX).
    BufferSize = 65535U;
    // Pointer pointing at the last element.
    // Result should point at first element after pointer update.
    Pointer = BufferSize - 1U;
    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv_IncrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer with max buffer size and pointer at the last element.");

    // Pointer pointing at the first element.
    // Result should point at the second element after pointer update.
    Pointer = 1U;
    TEST_ASSERT_EQUAL_MESSAGE(2U, CogPackerPriv_IncrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer from first to second element.");

    // Test most common update, i.e., not at buffer edge.
    Pointer = 123U;
    TEST_ASSERT_EQUAL_MESSAGE(124U, CogPackerPriv_IncrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer.");
}

void SUT_CogPackerPriv_DecrementCircularBufferPointer(void)
{
    UINT16 BufferSize;
    UINT16 Pointer;

    // Test with shortest possible buffer (size 1).
    // Result should point at first element after pointer update.
    BufferSize = 1U;
    Pointer    = 0U;
    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv_DecrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer with buffer size = 1.");

    // Test with largest possible buffer (size UINT16_MAX).
    BufferSize = 65535U;
    // Pointer pointing at the first element.
    // Result should point at last element after pointer update.
    Pointer = 0U;
    TEST_ASSERT_EQUAL_MESSAGE(BufferSize - 1U, CogPackerPriv_DecrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer with max buffer size and pointer at the first element.");

    // Pointer pointing at the second element.
    // Result should point at the first element after pointer update.
    Pointer = 1U;
    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv_DecrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer from second to first element.");

    // Test most common update, i.e., not at buffer edge.
    Pointer = 123U;
    TEST_ASSERT_EQUAL_MESSAGE(122U, CogPackerPriv_DecrementCircularBufferPointer(Pointer, BufferSize),
                              "Incorrect update of pointer.");
}

void SUT_CogPackerPriv_I32RightShift(void)
{
    int i;
    INT32 rand_a_32, resdata_32;
    UINT8 sc;
    double rand_a_dbl, resdata_dbl;

    for (i = 0; i < 1000; i++)
    {
        // Safe for large RAND_MAX.
        rand_a_32  = SafeRandINT32(INT32_MIN, INT32_MAX);
        rand_a_dbl = (double) rand_a_32;
        sc         = (UINT8) (0xF & rand());

        resdata_32  = CogPackerPriv_I32RightShift(rand_a_32, sc);
        resdata_dbl = (rand_a_dbl) / pow((double) 2, sc);

        // Rounding.
        if (resdata_dbl < 0)
        {
            resdata_dbl -= 0.5;
        }
        else
        {
            resdata_dbl += 0.5;
        }

        TEST_ASSERT_DOUBLE_WITHIN((double) 1.0, resdata_dbl, (double) resdata_32);
    }
}

void SUT_CogPackerPriv_X86LeftShift(void)
{
    INT32 ExpectedValuePositive;
    UINT32 ValuePositive;
    INT32 ValueNegative;
    INT32 ExpectedValueNegative;
    UINT8 ValueBit;
    UINT8 LoopShift;

    // A. Large range test.
    for (ValueBit = 0U; ValueBit < 31U; ValueBit++)
    {
        ValuePositive = (UINT32) (1U << ValueBit);
        ValueNegative = -(INT32) ValuePositive;
        for (LoopShift = 0U; LoopShift < 31U - ValueBit; LoopShift++)
        {
            // Test positive value.
            ExpectedValuePositive = ValuePositive << LoopShift;
            TEST_ASSERT_EQUAL((INT32) ExpectedValuePositive, CogPackerPriv_X86LeftShift((INT32) ValuePositive, LoopShift));

            // Test negative value.
            ExpectedValueNegative = -((INT32) ExpectedValuePositive);
            TEST_ASSERT_EQUAL(ExpectedValueNegative, CogPackerPriv_X86LeftShift((INT32) ValueNegative, LoopShift));
        }
    }
}

void SUT_CogPackerPriv_ProcessCogsFromRte(void)
{
    WhlSpdEdge1* RteBufferPtr;
    UINT8 WheelIndex;
    UINT8 SensorError;

    for (SensorError = 0U; SensorError <= 1U; SensorError++)
    {
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            switch (WheelIndex)
            {
                case ND_FL:
                    RteBufferPtr = (WhlSpdEdge1*) Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe();
                    break;
                case ND_FR:
                    RteBufferPtr = (WhlSpdEdge1*) Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi();
                    break;
                case ND_RL:
                    RteBufferPtr = (WhlSpdEdge1*) Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe();
                    break;
                case ND_RR:
                    RteBufferPtr = (WhlSpdEdge1*) Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi();
                    break;
            }
            memset((void*) RteBufferPtr, 0U, sizeof(WhlSpdEdge1));

            RteBufferPtr->TiStamp[0] = WheelIndex * 1000U;
            RteBufferPtr->TiStamp[1] = WheelIndex * 1000U + 100U;
            RteBufferPtr->TiStamp[2] = WheelIndex * 1000U + 200U;
            RteBufferPtr->NrOfEdge   = 3U;

            // No errors.
            RteBufferPtr->St = SensorError;

            WrapCogPackerPriv_RegisterCog_Expect(WheelIndex, COGPACKER_PRIV_CONVERT_COG(WheelIndex * 1000U));
            WrapCogPackerPriv_RegisterCog_Expect(WheelIndex, COGPACKER_PRIV_CONVERT_COG(WheelIndex * 1000U + 100U));
            WrapCogPackerPriv_RegisterCog_Expect(WheelIndex, COGPACKER_PRIV_CONVERT_COG(WheelIndex * 1000U + 200U));
        }

        CogPackerPriv_ProcessCogsFromRte();

        if (SensorError == 0U)
        {
            TEST_ASSERT_EQUAL(0U, CogPackerPriv.WheelCogBuffer.SensorError);
        }
        else
        {
            TEST_ASSERT_EQUAL(0b1111U, CogPackerPriv.WheelCogBuffer.SensorError);
        }
    }
}

void SUT_CogPackerPriv_RegisterCog(void)
{
    UINT8 BufferFlag;
    UINT8 WheelIndex;
    UINT16 BufferCounter = 168U;
    COG_TIC_TYPE TicData = 200;

    // A1. Test if increment of internal counter and cog input to buffer is handled if cog buffer is full.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = ((UINT8) COGONBUS_BUFFER_LENGTH) - 1U;
        CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    }

    CogPackerPriv.WheelCogBuffer.BufferError = 0U;

    BufferFlag = 0U;
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        ND_SET_BIT(BufferFlag, WheelIndex);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn((UINT8) COGONBUS_BUFFER_LENGTH - 1U,
                                                                         COGONBUS_BUFFER_LENGTH, 0U);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
        CogPackerPriv_RegisterCog(WheelIndex, TicData);
        TEST_ASSERT_EQUAL_MESSAGE(((UINT32) 0), (UINT32) CogPackerPriv.WheelCogBuffer.Counter[WheelIndex],
                                  "A1. CogPackerPriv.WheelCogBuffer.Counter not correct for buffer full!");
        TEST_ASSERT_EQUAL_MESSAGE((UINT32) TicData,
                                  (UINT32) CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][COGONBUS_BUFFER_LENGTH - 1U],
                                  "A1. The cog was not added buffer when it is supposed to!");
        TEST_ASSERT_EQUAL_MESSAGE((UINT32) 1U, (UINT32) CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                                  "A1. cog was not discarded when it was supposed to!");
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(BufferFlag, CogPackerPriv.WheelCogBuffer.BufferError,
                                        "A1. Buffer error not set when it was supposed to!");
    }

    // A2. Test if increment of internal counter and cog input to buffer is done correctly with empty buffer,
    //     if Counter == CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex].
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = 0U;
        CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    }

    CogPackerPriv.WheelCogBuffer.BufferError = 0U;
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
        CogPackerPriv_RegisterCog(WheelIndex, TicData);
        TEST_ASSERT_EQUAL_MESSAGE((UINT32) 1U, (UINT32) CogPackerPriv.WheelCogBuffer.Counter[WheelIndex],
                                  "A2. Increment of CogPackerPriv.WheelCogBuffer.Counter failed!");
        TEST_ASSERT_EQUAL_MESSAGE(
            (UINT32) TicData,
            (UINT32) CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][CogPackerPriv.WheelCogBuffer.Counter[WheelIndex] - 1U],
            "A2. The cog is not added to the buffer!");
        TEST_ASSERT_EQUAL_MESSAGE((UINT32) 0U, (UINT32) CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                                  "A2. cog was discarded when it was not supposed to!");
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.WheelCogBuffer.BufferError,
                                        "A1. Buffer error set when it was not supposed to!");
    }

    // A3. Test if cog data is added to buffer in normal conditions,
    //     if Counter != CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex].
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = BufferCounter;
    }

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(1U, COGONBUS_BUFFER_LENGTH, 2U);
        CogPackerPriv_RegisterCog(WheelIndex, TicData);
        TEST_ASSERT_EQUAL_MESSAGE((UINT32) 2U, (UINT32) CogPackerPriv.WheelCogBuffer.Counter[WheelIndex],
                                  "A3. Increment of CogPackerPriv.WheelCogBuffer.Counter failed!");
        TEST_ASSERT_EQUAL_MESSAGE(
            (UINT32) TicData,
            (UINT32) CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][CogPackerPriv.WheelCogBuffer.Counter[WheelIndex] - 1U],
            "A3. The cog is not added to the buffer!");
        TEST_ASSERT_EQUAL_MESSAGE(BufferCounter, CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                                  "A3. cog was discarded when it was not supposed to!");
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.WheelCogBuffer.BufferError,
                                        "A1. Buffer error set when it was not supposed to!");
    }

    // A4. Test if cog data is added correctly to buffer if buffer is full,
    //     Counter == CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] - 1.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = BufferCounter - 1U;
        CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = BufferCounter;
    }
    CogPackerPriv.WheelCogBuffer.BufferError = 0U;
    BufferFlag                               = 0U;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        ND_SET_BIT(BufferFlag, WheelIndex);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(BufferCounter - 1U, COGONBUS_BUFFER_LENGTH, BufferCounter);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(BufferCounter, COGONBUS_BUFFER_LENGTH, BufferCounter + 1);
        CogPackerPriv_RegisterCog(WheelIndex, TicData);
        TEST_ASSERT_EQUAL_MESSAGE(BufferCounter, CogPackerPriv.WheelCogBuffer.Counter[WheelIndex],
                                  "A4. CogPackerPriv.WheelCogBuffer.Counter not incremented correctly when buffer full!");
        TEST_ASSERT_EQUAL_MESSAGE(BufferCounter + 1, CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                                  "A4. CogPackerPriv.WheelCogBuffer.StartPointer not incremented correctly when buffer full!");
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(BufferFlag, CogPackerPriv.WheelCogBuffer.BufferError,
                                        "A1. Buffer error not set when it was supposed to!");
    }

    // A5. Test of buffer wrap around and buffer full.
    CogPackerPriv.WheelCogBuffer.BufferError = 0U;
    BufferFlag                               = 0U;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        ND_SET_BIT(BufferFlag, WheelIndex);
        CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = (UINT16) COGONBUS_BUFFER_LENGTH - 1U;
        CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] - 1U;
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(
            (UINT16) COGONBUS_BUFFER_LENGTH - 2U, COGONBUS_BUFFER_LENGTH, (UINT16) COGONBUS_BUFFER_LENGTH - 1U);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                                                                         (UINT16) COGONBUS_BUFFER_LENGTH, 0);
        CogPackerPriv_RegisterCog(WheelIndex, TicData);
        TEST_ASSERT_EQUAL_MESSAGE(((UINT32) 0U), (UINT32) CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                                  "A5. CogPackerPriv.WheelCogBuffer.StartPointer not handled correctly when buffer is full!");
        TEST_ASSERT_EQUAL_MESSAGE(COGONBUS_BUFFER_LENGTH - 1U, (UINT32) CogPackerPriv.WheelCogBuffer.Counter[WheelIndex],
                                  "A5. CogPackerPriv.WheelCogBuffer.StartPointer not handled correctly when buffer is full!");
        TEST_ASSERT_EQUAL_UINT8_MESSAGE(BufferFlag, CogPackerPriv.WheelCogBuffer.BufferError,
                                        "A1. Buffer error not set when it was supposed to!");
    }
}


void SUT_CogPackerPriv_LockCounters(void)
{
    UINT8 WheelIndex = ND_FL;
    TIC TicData;

    // Create buffer
    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 0U;
    CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = 0U;

    TicData = 300;
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
    CogPackerPriv_RegisterCog(WheelIndex, TicData);
    TicData = 5000;
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(1U, COGONBUS_BUFFER_LENGTH, 2U);
    CogPackerPriv_RegisterCog(WheelIndex, TicData);
    TicData = 6500;
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(2U, COGONBUS_BUFFER_LENGTH, 3U);
    CogPackerPriv_RegisterCog(WheelIndex, TicData);

    // Test number of cogs in the buffer
    CogPackerPriv_LockCounters();
    TEST_ASSERT_EQUAL_MESSAGE(3, CogPackerPriv.NoCogsNow[WheelIndex],
                              "The function CogPackerPriv_LockCounters() does not return the correct size of the buffer.");
    TEST_ASSERT_EQUAL_MESSAGE(CogPackerPriv.WheelCogBuffer.Counter[WheelIndex], CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex],
                              "The function CogPackerPriv_LockCounters() does not set the EndPointer correctly.");

    TicData = 300;
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(3U, COGONBUS_BUFFER_LENGTH, 4U);
    CogPackerPriv_RegisterCog(WheelIndex, TicData);
    TicData = 700;
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(4U, COGONBUS_BUFFER_LENGTH, 5U);
    CogPackerPriv_RegisterCog(WheelIndex, TicData);
    TicData = 1100;
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(5U, COGONBUS_BUFFER_LENGTH, 6U);
    CogPackerPriv_RegisterCog(WheelIndex, TicData);

    // Test number of cogs in the buffer again
    CogPackerPriv_LockCounters();
    TEST_ASSERT_EQUAL_MESSAGE(6, CogPackerPriv.NoCogsNow[WheelIndex],
                              "The function CogPackerPriv_LockCounters() does not return the correct size of the buffer.");
    TEST_ASSERT_EQUAL_MESSAGE(CogPackerPriv.WheelCogBuffer.Counter[WheelIndex], CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex],
                              "The function CogPackerPriv_LockCounters() does not set the EndPointer correctly.");

    // Wrap-around of the buffer.
    CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = 3U;
    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 5U;
    CogPackerPriv_LockCounters();
    TEST_ASSERT_EQUAL_MESSAGE(COGONBUS_BUFFER_LENGTH - 2U, CogPackerPriv.NoCogsNow[WheelIndex],
                              "The function CogPackerPriv_LockCounters() does not return the correct size of the buffer.");
    TEST_ASSERT_EQUAL_MESSAGE(CogPackerPriv.WheelCogBuffer.Counter[WheelIndex], CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex],
                              "The function CogPackerPriv_LockCounters() does not set the EndPointer correctly.");
}

void SUT_CogPackerPriv_LockErrors(void)
{
    CogPackerPriv.WheelCogBuffer.SensorError = 0U;
    CogPackerPriv.WheelCogBuffer.BufferError = 0U;

    CogPackerPriv.SensorError = 0U;
    CogPackerPriv.BufferError = 0U;

    CogPackerPriv_LockErrors();

    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv.SensorError, "CogPackerPriv.WheelCogBuffer.SensorError not correct.");
    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv.BufferError, "CogPackerPriv.WheelCogBuffer.BufferError not correct.");

    TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.WheelCogBuffer.SensorError,
                                    "CogPackerPriv.WheelCogBuffer.SensorError not reset.");
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.WheelCogBuffer.BufferError,
                                    "CogPackerPriv.WheelCogBuffer.BufferError not reset.");

    CogPackerPriv_LockErrors();

    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv.SensorError, "CogPackerPriv.WheelCogBuffer.SensorError not correct.");
    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv.BufferError, "CogPackerPriv.WheelCogBuffer.BufferError not correct.");

    TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.WheelCogBuffer.SensorError,
                                    "CogPackerPriv.WheelCogBuffer.SensorError not reset.");
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.WheelCogBuffer.BufferError,
                                    "CogPackerPriv.WheelCogBuffer.BufferError not reset.");
}

void SUT_CogPackerPriv_CreateDataHeader(void)
{
    UINT8 Header;

    CogPackerPriv.SequenceCounter = 0U;

    // No error.
    CogPackerPriv.SensorError = 0U;
    CogPackerPriv.BufferError = 0U;
    Header                    = CogPackerPriv_CreateDataHeader();
    TEST_ASSERT(ND_BITS_HIGH(Header, COGONBUS_MSG_HEADER_BITS_ERROR));

    // Sensor error.
    CogPackerPriv.SensorError = 1U;
    CogPackerPriv.BufferError = 0U;
    Header                    = CogPackerPriv_CreateDataHeader();
    TEST_ASSERT(ND_BITS_LOW(Header, COGONBUS_MSG_HEADER_BITS_ERROR));

    // Buffer error.
    CogPackerPriv.SensorError = 0U;
    CogPackerPriv.BufferError = 1U;
    Header                    = CogPackerPriv_CreateDataHeader();
    TEST_ASSERT(ND_BITS_LOW(Header, COGONBUS_MSG_HEADER_BITS_ERROR));

    // All errors.
    CogPackerPriv.SensorError = 1U;
    CogPackerPriv.BufferError = 1U;
    Header                    = CogPackerPriv_CreateDataHeader();
    TEST_ASSERT(ND_BITS_LOW(Header, COGONBUS_MSG_HEADER_BITS_ERROR));

    // Test the sequence counter part
    CogPackerPriv.SensorError = 0U;
    CogPackerPriv.BufferError = 0U;

    CogPackerPriv.SequenceCounter = 0U;
    Header                        = CogPackerPriv_CreateDataHeader();
    TEST_ASSERT_EQUAL_UINT8(0U, Header & COGONBUS_MSG_HEADER_BITS_COUNTER);

    CogPackerPriv.SequenceCounter = 1U;
    Header                        = CogPackerPriv_CreateDataHeader();
    TEST_ASSERT_EQUAL_UINT8(1U, Header & COGONBUS_MSG_HEADER_BITS_COUNTER);

    CogPackerPriv.SequenceCounter = COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE;
    Header                        = CogPackerPriv_CreateDataHeader();
    TEST_ASSERT_EQUAL_UINT8(COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE, Header & COGONBUS_MSG_HEADER_BITS_COUNTER);
}

void SUT_CogPackerPriv_MoveCogBufferPointer(void)
{
    UINT8 WheelIndex = ND_FL;

    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 10U;

    CogPackerPriv_MoveCogBufferPointer(WheelIndex);

    TEST_ASSERT_EQUAL_MESSAGE(CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                              CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex],
                              "MoveCogBufferPointer did not move the startpointer to the end of the cogbuffer.");
}

void SUT_CogPackerPriv_SwitchBuffers(void)
{
    CogPackerPriv.BufferIndex = 0U;

    // Switch 0 -> 1.
    CogPackerPriv_SwitchBuffers();

    TEST_ASSERT_EQUAL_MESSAGE(1U, CogPackerPriv.BufferIndex, "CogPackerPriv_SwitchBuffers incorrect!");

    // Switch 1 -> 0.
    CogPackerPriv_SwitchBuffers();

    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv.BufferIndex, "CogPackerPriv_SwitchBuffers incorrect!");
}

void SUT_CogPackerPriv_GetWriteBufferIndex(void)
{
    CogPackerPriv.BufferIndex = 1U;

    TEST_ASSERT_EQUAL_MESSAGE(1U, CogPackerPubl_GetWriteBufferIndex(), "CogPackerPriv_GetWriteBufferIndex incorrect!");
}

void SUT_CogPackerPriv_GetReadBufferIndex(void)
{
    CogPackerPriv.BufferIndex = 1U;

    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPubl_GetReadBufferIndex(), "CogPackerPriv_GetReadBufferIndex incorrect!");

    CogPackerPriv.BufferIndex = 0U;

    TEST_ASSERT_EQUAL_MESSAGE(1U, CogPackerPubl_GetReadBufferIndex(), "CogPackerPriv_GetReadBufferIndex incorrect!");
}

void SUT_CogPackerPriv_CalculatePackingParameters(void)
{
    // A. Not enough cogs for packing delta delta tics.
    CogPackerPriv.NoCogsNow[ND_FL] = 2U;
    CogPackerPriv.NoCogsNow[ND_FR] = 2U;
    CogPackerPriv.NoCogsNow[ND_RL] = 1U;
    CogPackerPriv.NoCogsNow[ND_RR] = 1U;

    WrapCogPackerPriv_CalculateTicsPerSlot_Expect();

    CogPackerPriv_CalculatePackingParameters();

    TEST_ASSERT_EQUAL_UINT8(6U, CogPackerPriv.TotalNoOfLeadingCogs);
    TEST_ASSERT_EQUAL_UINT8(0U, CogPackerPriv.NumberOfCogsPacked);

    // B. Enough cogs for packing delta delta tics.
    CogPackerPriv.NoCogsNow[ND_FL] = 5U;
    CogPackerPriv.NoCogsNow[ND_FR] = 7U;
    CogPackerPriv.NoCogsNow[ND_RL] = 3U;
    CogPackerPriv.NoCogsNow[ND_RR] = 1U;

    WrapCogPackerPriv_CalculateTicsPerSlot_Expect();

    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTic_ExpectAndReturn(42U);
    WrapCogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked_ExpectAndReturn(7U, 9U, 17U);
    WrapCogPackerPriv_CalcPackingShift_ExpectAndReturn(42U, 17U, 3U);

    CogPackerPriv_CalculatePackingParameters();

    TEST_ASSERT_EQUAL_UINT8(7U, CogPackerPriv.TotalNoOfLeadingCogs);
    TEST_ASSERT_EQUAL_UINT8(9U, CogPackerPriv.NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_UINT16(42U, CogPackerPriv.MaxAbsDeltaDeltaTic);
    TEST_ASSERT_EQUAL_UINT32(17U, CogPackerPriv.MaxAbsDeltaDeltaTicPacked);
    TEST_ASSERT_EQUAL_UINT8(3U, CogPackerPriv.PackingShift);

    // C. Not enough cogs for packing delta delta tics, and a sensor error present.
    CogPackerPriv.NoCogsNow[ND_FL] = 2U;
    CogPackerPriv.NoCogsNow[ND_FR] = 2U;
    CogPackerPriv.NoCogsNow[ND_RL] = 1U;
    CogPackerPriv.NoCogsNow[ND_RR] = 1U;

    ND_SET_BIT(CogPackerPriv.SensorError, ND_FR);

    WrapCogPackerPriv_CalculateTicsPerSlot_Expect();

    CogPackerPriv_CalculatePackingParameters();

    TEST_ASSERT_EQUAL_UINT8(4U, CogPackerPriv.TotalNoOfLeadingCogs);
    TEST_ASSERT_EQUAL_UINT8(0U, CogPackerPriv.NumberOfCogsPacked);
}

void SUT_CogPackerPriv_CalculateTicsPerSlot(void)
{
    UINT8 WheelIndex;

    // A. Test with UINT8_MAX
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = UINT8_MAX - WheelIndex;
    }

    CogPackerPriv_CalculateTicsPerSlot();

    TEST_ASSERT_EQUAL(14U, CogPackerPriv.TicsPerSlot[1U]);
    TEST_ASSERT_EQUAL(28U, CogPackerPriv.TicsPerSlot[0U]);

    // B. Test with COGONBUS_BUFFER_LENGTH (240)
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = COGONBUS_BUFFER_LENGTH - WheelIndex;
    }

    CogPackerPriv_CalculateTicsPerSlot();

    TEST_ASSERT_EQUAL(13U, CogPackerPriv.TicsPerSlot[1U]);
    TEST_ASSERT_EQUAL(26U, CogPackerPriv.TicsPerSlot[0U]);

    // C. Test with plausible value
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 100 - WheelIndex;
    }

    CogPackerPriv_CalculateTicsPerSlot();

    TEST_ASSERT_EQUAL(6U, CogPackerPriv.TicsPerSlot[1U]);
    TEST_ASSERT_EQUAL(12U, CogPackerPriv.TicsPerSlot[0U]);

}

void SUT_CogPackerPriv_InitPackStates(void)
{
    UINT8 WriteBufferIndex;

    for (WriteBufferIndex = 0U; WriteBufferIndex < 2; WriteBufferIndex++)
    {
        switch (WriteBufferIndex)
        {
            case 0U:
                WrapCogPackerPubl_GetWriteBufferIndex_ExpectAndReturn(0U);
                break;
            case 1U:
                WrapCogPackerPubl_GetWriteBufferIndex_ExpectAndReturn(1U);
                break;
        }

        CogPackerPriv.SensorError = 0U;

        CogPackerPriv.NoCogsNow[ND_FL] = 2;  // 2*16 bits of information.
        CogPackerPriv.NoCogsNow[ND_FR] = 5;  // 2*16 bits + 3*(10 + 1) bits = 65 bits of information.
        CogPackerPriv.NoCogsNow[ND_RL] = 10; // 2*16 bits + 8*(10 + 1) bits = 120 bits of information.
        // Note: the number of cogs for RR doesn't matter.

        CogPackerPriv.PackingBits = 10;

        WrapCogPackerPriv_InitPackState_Expect(&CogPackerPriv.PackState[ND_FL], CogPackerPriv.PackedData[WriteBufferIndex]);

        WrapCogPackerPriv_InitPackStateWithOffset_Expect(&CogPackerPriv.PackState[ND_FR],
                                                         CogPackerPriv.PackedData[WriteBufferIndex], 32U);
        WrapCogPackerPriv_InitPackStateWithOffset_Expect(&CogPackerPriv.PackState[ND_RL],
                                                         CogPackerPriv.PackedData[WriteBufferIndex],
                                                         97U); // 32 + 65
        WrapCogPackerPriv_InitPackStateWithOffset_Expect(&CogPackerPriv.PackState[ND_RR],
                                                         CogPackerPriv.PackedData[WriteBufferIndex],
                                                         217U); // 97 + 120

        CogPackerPriv_InitPackStates();
    }

    for (WriteBufferIndex = 0U; WriteBufferIndex < 2; WriteBufferIndex++)
    {
        switch (WriteBufferIndex)
        {
            case 0U:
                WrapCogPackerPubl_GetWriteBufferIndex_ExpectAndReturn(0U);
                break;
            case 1U:
                WrapCogPackerPubl_GetWriteBufferIndex_ExpectAndReturn(1U);
                break;
        }

        CogPackerPriv.SensorError = 0U;
        ND_SET_BIT(CogPackerPriv.SensorError, ND_FR); // FR has a sensor error, so no tic data should be packed for that wheel.

        WrapCogPackerPriv_InitPackState_Expect(&CogPackerPriv.PackState[ND_FL], CogPackerPriv.PackedData[WriteBufferIndex]);

        WrapCogPackerPriv_InitPackStateWithOffset_Expect(&CogPackerPriv.PackState[ND_FR],
                                                         CogPackerPriv.PackedData[WriteBufferIndex], 32U);
        WrapCogPackerPriv_InitPackStateWithOffset_Expect(&CogPackerPriv.PackState[ND_RL],
                                                         CogPackerPriv.PackedData[WriteBufferIndex],
                                                         32U); // 32 + 0, since FR has sensor error.
        WrapCogPackerPriv_InitPackStateWithOffset_Expect(&CogPackerPriv.PackState[ND_RR],
                                                         CogPackerPriv.PackedData[WriteBufferIndex],
                                                         152U); // 32 + 120

        CogPackerPriv_InitPackStates();
    }
}

void SUT_CogPackerPriv_PackLeadingTics(void)
{
    memset(&CogPackerPriv.WheelCogBuffer, 0, sizeof(typeWheelCogPackerBuffer));

    // FL has two tics in the buffer.
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
    CogPackerPriv_RegisterCog(ND_FL, 1000U);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(1U, COGONBUS_BUFFER_LENGTH, 2U);
    CogPackerPriv_RegisterCog(ND_FL, 1100U);

    // FR has only one tic in the buffer.
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
    CogPackerPriv_RegisterCog(ND_FR, 2000U);

    // RL has no tics in the buffer.

    // RR has tics, but there is also a sensor error for that wheel.
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
    CogPackerPriv_RegisterCog(ND_RR, 4100U);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(1U, COGONBUS_BUFFER_LENGTH, 2U);
    CogPackerPriv_RegisterCog(ND_RR, 4400U);
    ND_SET_BIT(CogPackerPriv.SensorError, ND_RR);

    CogPackerPriv_LockCounters();

    // FL
    WrapCogPackerPriv_Pack_Expect(&CogPackerPriv.PackState[ND_FL], 1000, 16U);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(CogPackerPriv.WheelCogBuffer.StartPointer[ND_FL],
                                                                     COGONBUS_BUFFER_LENGTH,
                                                                     CogPackerPriv.WheelCogBuffer.StartPointer[ND_FL] + 1U);
    WrapCogPackerPriv_Pack_Expect(&CogPackerPriv.PackState[ND_FL], 100, 16U);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(CogPackerPriv.WheelCogBuffer.StartPointer[ND_FL] + 1U,
                                                                     COGONBUS_BUFFER_LENGTH,
                                                                     CogPackerPriv.WheelCogBuffer.StartPointer[ND_FL] + 2U);

    // FR
    WrapCogPackerPriv_Pack_Expect(&CogPackerPriv.PackState[ND_FR], 2000, 16U);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(CogPackerPriv.WheelCogBuffer.StartPointer[ND_FR],
                                                                     COGONBUS_BUFFER_LENGTH,
                                                                     CogPackerPriv.WheelCogBuffer.StartPointer[ND_FR] + 1U);

    CogPackerPriv_PackLeadingTics();

    TEST_ASSERT_EQUAL_UINT16(100U, CogPackerPriv.LastDeltaTic[ND_FL]);
    TEST_ASSERT_EQUAL_UINT16(100U, CogPackerPriv.DeltaTicUnpacked[ND_FL]);
    TEST_ASSERT_EQUAL_UINT16(1100U, CogPackerPriv.TicUnpacked[ND_FL]);

    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.LastDeltaTic[ND_FR]);
    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.DeltaTicUnpacked[ND_FR]);
    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.TicUnpacked[ND_FR]);

    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.LastDeltaTic[ND_RL]);
    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.DeltaTicUnpacked[ND_RL]);
    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.TicUnpacked[ND_RL]);

    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.LastDeltaTic[ND_RR]);
    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.DeltaTicUnpacked[ND_RR]);
    TEST_ASSERT_EQUAL_UINT16(0U, CogPackerPriv.TicUnpacked[ND_RR]);

    TEST_ASSERT_EQUAL_UINT8(2U, CogPackerPriv.WheelCogBuffer.StartPointer[ND_FL]);
    TEST_ASSERT_EQUAL_UINT8(1U, CogPackerPriv.WheelCogBuffer.StartPointer[ND_FR]);
    TEST_ASSERT_EQUAL_UINT8(0U, CogPackerPriv.WheelCogBuffer.StartPointer[ND_RL]);
    TEST_ASSERT_EQUAL_UINT8(0U, CogPackerPriv.WheelCogBuffer.StartPointer[ND_RR]);
}

void SUT_CogPackerPriv_PackTicsInPart(void)
{

    // A. No sensor errors.
    WrapCogPackerPriv_PackTicsInPartPerWheel_Expect(ND_FL);
    WrapCogPackerPriv_PackTicsInPartPerWheel_Expect(ND_FR);
    WrapCogPackerPriv_PackTicsInPartPerWheel_Expect(ND_RL);
    WrapCogPackerPriv_PackTicsInPartPerWheel_Expect(ND_RR);

    CogPackerPriv_PackTicsInPart();

    // B. Sensor error on RL.
    ND_SET_BIT(CogPackerPriv.SensorError, ND_RL);

    WrapCogPackerPriv_PackTicsInPartPerWheel_Expect(ND_FL);
    WrapCogPackerPriv_PackTicsInPartPerWheel_Expect(ND_FR);
    WrapCogPackerPriv_PackTicsInPartPerWheel_Expect(ND_RR);

    CogPackerPriv_PackTicsInPart();
}

void SUT_CogPackerPriv_PackTicsInPartPerWheel(void)
{
    UINT8 WheelIndex = ND_FL;
    UINT8 TicsToPack;

    // A. Nothing to pack.
    memset(&CogPackerPriv.WheelCogBuffer, 0, sizeof(typeWheelCogPackerBuffer));
    CogPackerPriv.TicsPerSlot[0U] = 10U;

    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 2U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 2U;

    // Execute
    CogPackerPriv_PackTicsInPartPerWheel(WheelIndex);

    // B. Pack all of the available buffer, no pack shift.
    memset(&CogPackerPriv.WheelCogBuffer, 0, sizeof(typeWheelCogPackerBuffer));
    CogPackerPriv.ExecutionSlot   = 0U;
    CogPackerPriv.PackingShift    = 0U;
    CogPackerPriv.TicsPerSlot[0U] = 10U;

    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 2U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 5U;

    for (TicsToPack = 0U; TicsToPack < 3U; TicsToPack++)
    {
        WrapCogPackerPriv_GetDeltaDeltaTic_ExpectAndReturn(WheelIndex, 100);
        WrapCogPackerPriv_PackDeltaDeltaTic_Expect(100, WheelIndex);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] + TicsToPack, COGONBUS_BUFFER_LENGTH,
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] + TicsToPack + 1U);
    }

    // Execute
    CogPackerPriv_PackTicsInPartPerWheel(WheelIndex);

    TEST_ASSERT_EQUAL_UINT8(CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex],
                            CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]);

    // C.1 Pack limited by CogPackerPriv.TicsPerSlot, non-zero pack shift. ExecutionSlot = 0U;
    memset(&CogPackerPriv.WheelCogBuffer, 0, sizeof(typeWheelCogPackerBuffer));
    CogPackerPriv.ExecutionSlot   = 0U;
    CogPackerPriv.PackingShift    = 1U;
    CogPackerPriv.TicsPerSlot[0U] = 2U;
    CogPackerPriv.TicsPerSlot[1U] = 5U;

    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 2U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 50U;

    for (TicsToPack = 0U; TicsToPack < 2U; TicsToPack++)
    {
        WrapCogPackerPriv_GetDeltaDeltaTic_ExpectAndReturn(WheelIndex, 100);
        WrapCogPackerPriv_I32RightShift_ExpectAndReturn(100U, CogPackerPriv.PackingShift, 50);
        WrapCogPackerPriv_CompensateDeltaDeltaTic_ExpectAndReturn(50, WheelIndex, 51);
        WrapCogPackerPriv_PackDeltaDeltaTic_Expect(51, WheelIndex);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] + TicsToPack, COGONBUS_BUFFER_LENGTH,
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] + TicsToPack + 1U);
    }

    // Execute
    CogPackerPriv_PackTicsInPartPerWheel(WheelIndex);

    TEST_ASSERT_EQUAL_UINT8(4U, CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex]);

    // C.1 Pack limited by CogPackerPriv.TicsPerSlot, non-zero pack shift. ExecutionSlot = COGPACKER_LAST_SLOT;
    memset(&CogPackerPriv.WheelCogBuffer, 0, sizeof(typeWheelCogPackerBuffer));
    CogPackerPriv.ExecutionSlot = COGPACKER_LAST_SLOT;

    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 2U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 50U;

    for (TicsToPack = 0U; TicsToPack < 5U; TicsToPack++)
    {
        WrapCogPackerPriv_GetDeltaDeltaTic_ExpectAndReturn(WheelIndex, 100);
        WrapCogPackerPriv_I32RightShift_ExpectAndReturn(100U, CogPackerPriv.PackingShift, 50);
        WrapCogPackerPriv_CompensateDeltaDeltaTic_ExpectAndReturn(50, WheelIndex, 51);
        WrapCogPackerPriv_PackDeltaDeltaTic_Expect(51, WheelIndex);
        WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] + TicsToPack, COGONBUS_BUFFER_LENGTH,
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] + TicsToPack + 1U);
    }

    // Execute
    CogPackerPriv_PackTicsInPartPerWheel(WheelIndex);

    TEST_ASSERT_EQUAL_UINT8(7U, CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex]);

}

void SUT_CogPackerPriv_GetDeltaDeltaTic(void)
{
    INT16 DeltaDeltaTic;
    UINT8 WheelIndex = ND_FL;

    CogPackerPriv.LastDeltaTic[WheelIndex] = 100U;

    CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][0] = 1000U;
    CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][1] = 1100U;
    CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][2] = 1250U;

    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 2U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 3U;

    WrapCogPackerPriv_DecrementCircularBufferPointer_ExpectAndReturn(2U, COGONBUS_BUFFER_LENGTH, 1U);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(50U, 50U);

    DeltaDeltaTic = CogPackerPriv_GetDeltaDeltaTic(WheelIndex);

    TEST_ASSERT_EQUAL_INT16(50U, DeltaDeltaTic);
    TEST_ASSERT_EQUAL_UINT16(150U, CogPackerPriv.LastDeltaTic[WheelIndex]);
}

void SUT_CogPackerPriv_PackDeltaDeltaTic(void)
{
    CogPackerPriv.PackingBits = 10U;

    // A: Pack a positive DeltaDeltaTic

    WrapCogPackerPriv_Pack_Expect(&CogPackerPriv.PackState[ND_FL], 0U, 1U);
    WrapCogPackerPriv_Pack_Expect(&CogPackerPriv.PackState[ND_FL], 100U, 10U);

    CogPackerPriv_PackDeltaDeltaTic(100, ND_FL);

    // A: Pack a negative DeltaDeltaTic

    WrapCogPackerPriv_Pack_Expect(&CogPackerPriv.PackState[ND_FL], 1U, 1U);
    WrapCogPackerPriv_Pack_Expect(&CogPackerPriv.PackState[ND_FL], 100U, 10U);

    CogPackerPriv_PackDeltaDeltaTic(-100, ND_FL);
}

void SUT_CogPackerPriv_CompensateDeltaDeltaTic(void)
{
    INT16 DeltaDeltaTic;
    UINT8 WheelIndex           = ND_FL;
    CogPackerPriv.PackingShift = 3U;

    CogPackerPriv.TicUnpacked[WheelIndex]      = 10000U;
    CogPackerPriv.DeltaTicUnpacked[WheelIndex] = 1000U;

    // A.1 Test that no compensation is done if ABS(DeltaDeltaTic) is equal to CogPackerPriv.MaxAbsDeltaDeltaTicPacked
    // DeltaDeltaTic positive
    CogPackerPriv.TicUnpacked[WheelIndex]      = 10000U;
    CogPackerPriv.DeltaTicUnpacked[WheelIndex] = 1000U;
    CogPackerPriv.MaxAbsDeltaDeltaTicPacked    = 100;

    WrapCogPackerPriv_X86LeftShift_ExpectAndReturn(100, CogPackerPriv.PackingShift, 800);

    // Execute
    DeltaDeltaTic = CogPackerPriv_CompensateDeltaDeltaTic(100, WheelIndex);

    TEST_ASSERT_EQUAL_INT16(100U, DeltaDeltaTic);
    TEST_ASSERT_EQUAL_UINT16(1800U, CogPackerPriv.DeltaTicUnpacked[WheelIndex]);
    TEST_ASSERT_EQUAL_UINT16(11800U, CogPackerPriv.TicUnpacked[WheelIndex]);

    // A.2 Test that no compensation is done if ABS(DeltaDeltaTic) is equal to CogPackerPriv.MaxAbsDeltaDeltaTicPacked
    // DeltaDeltaTic negative

    CogPackerPriv.TicUnpacked[WheelIndex]      = 10000U;
    CogPackerPriv.DeltaTicUnpacked[WheelIndex] = 1000U;
    CogPackerPriv.MaxAbsDeltaDeltaTicPacked    = 100;

    WrapCogPackerPriv_X86LeftShift_ExpectAndReturn(-100, CogPackerPriv.PackingShift, -800);

    // Execute
    DeltaDeltaTic = CogPackerPriv_CompensateDeltaDeltaTic(-100, WheelIndex);

    TEST_ASSERT_EQUAL_INT16(-100, DeltaDeltaTic);
    TEST_ASSERT_EQUAL_UINT16(200U, CogPackerPriv.DeltaTicUnpacked[WheelIndex]);
    TEST_ASSERT_EQUAL_UINT16(10200U, CogPackerPriv.TicUnpacked[WheelIndex]);

    // B.1. Check that no compensation is done if the unpacked tic is within PackingScaleHalf of the real tic.
    // Positive TicDiff
    CogPackerPriv.MaxAbsDeltaDeltaTicPacked = UINT16_MAX;

    CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][0] = 14800U + 2U;
    CogPackerPriv.TicUnpacked[WheelIndex]              = 10000U - 3U; // TicUnpacked has drifted by 3.
    CogPackerPriv.DeltaTicUnpacked[WheelIndex]         = 4000U;
    // The above would mean that the unshifted DeltaDeltaTic should be 802, but that will be rounded to
    // 100 when shifting by PackingShift of 3. So the unpacked DeltaDeltaTic will be 800 and since
    // TicUnpacked has drifted from earlier roundings, TicUnpacked will be more than PackingScaleHalf from
    // the real tic after unpacking and thus needs to be compensated.

    WrapCogPackerPriv_X86LeftShift_ExpectAndReturn(100, CogPackerPriv.PackingShift, 800);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(5, 5); // Not within PackingScaleHalf.
    WrapCogPackerPriv_X86LeftShift_ExpectAndReturn(101, CogPackerPriv.PackingShift, 808);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(-3, -3); // Now compensated after one loop, so within PackingScaleHalf.

    // Execute
    DeltaDeltaTic = CogPackerPriv_CompensateDeltaDeltaTic(100, WheelIndex);

    TEST_ASSERT_EQUAL_INT16(101, DeltaDeltaTic);
    TEST_ASSERT_EQUAL_UINT16(4808U, CogPackerPriv.DeltaTicUnpacked[WheelIndex]);
    TEST_ASSERT_EQUAL_UINT16(14805U, CogPackerPriv.TicUnpacked[WheelIndex]);

    // B.2. Check that no compensation is done if the unpacked tic is within PackingScaleHalf of the real tic.
    // Negative TicDiff
    CogPackerPriv.MaxAbsDeltaDeltaTicPacked = UINT16_MAX;

    CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][0] = 13200U - 2U;
    CogPackerPriv.TicUnpacked[WheelIndex]              = 10000U - 3U; // TicUnpacked has drifted by 3.
    CogPackerPriv.DeltaTicUnpacked[WheelIndex]         = 4000U;
    // The above would mean that the unshifted DeltaDeltaTic should be -799, but that will be rounded to
    // -99 when shifting by PackingShift of 3. So the unpacked DeltaDeltaTic will be -792 and since
    // TicUnpacked has drifted from earlier roundings, TicUnpacked will be more than PackingScaleHalf from
    // the real tic after unpacking and thus needs to be compensated.

    WrapCogPackerPriv_X86LeftShift_ExpectAndReturn(-99, CogPackerPriv.PackingShift, -792);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(-7, -7); // Not within PackingScaleHalf.
    WrapCogPackerPriv_X86LeftShift_ExpectAndReturn(-100, CogPackerPriv.PackingShift, -800);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(1, 1); // Now compensated after one loop, so within PackingScaleHalf.

    // Execute
    DeltaDeltaTic = CogPackerPriv_CompensateDeltaDeltaTic(-99, WheelIndex);

    TEST_ASSERT_EQUAL_INT16(-100, DeltaDeltaTic);
    TEST_ASSERT_EQUAL_UINT16(3200U, CogPackerPriv.DeltaTicUnpacked[WheelIndex]);
    TEST_ASSERT_EQUAL_UINT16(13197U, CogPackerPriv.TicUnpacked[WheelIndex]);
}

void SUT_CogPackerPriv_PackHeader(void)
{
    typeCogPackerPackState State;
    UINT8 WheelIndex;
    UINT8 WriteBufferIndex;

    // Set the number of tics in the buffer.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 43U;
    }

    CogPackerPriv.PackingShift = 1U;
    CogPackerPriv.PackingBits  = 10U;

    for (WriteBufferIndex = 0U; WriteBufferIndex <= 1U; WriteBufferIndex++)
    {
        switch (WriteBufferIndex)
        {
            case 0U:
                WrapCogPackerPubl_GetWriteBufferIndex_IgnoreAndReturn(0U);
                break;
            case 1U:
                WrapCogPackerPubl_GetWriteBufferIndex_IgnoreAndReturn(1U);
                break;
        }

        // A. No errors.
        WrapCogPackerPriv_InitPackState_Expect(&State, CogPackerPriv.PackHeader[WriteBufferIndex]);
        WrapCogPackerPriv_InitPackState_IgnoreArg_State();

        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_GetHeaderErrorValue_ExpectAndReturn(WheelIndex, 0U);
            WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.NoCogsNow[WheelIndex], 8U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.PackingShift, 4U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.PackingBits, 4U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }

        // Execute
        CogPackerPriv_PackHeader();

        // B. CogPackerPriv_GetHeaderErrorValue returns error code (COGONBUS_ERROR_VALUE_BUFFER).
        WrapCogPackerPriv_InitPackState_Expect(&State, CogPackerPriv.PackHeader[WriteBufferIndex]);
        WrapCogPackerPriv_InitPackState_IgnoreArg_State();

        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_GetHeaderErrorValue_ExpectAndReturn(WheelIndex, COGONBUS_ERROR_VALUE_BUFFER);
            WrapCogPackerPriv_Pack_Expect(&State, COGONBUS_ERROR_VALUE_BUFFER, 8U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.PackingShift, 4U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.PackingBits, 4U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }

        // Execute
        CogPackerPriv_PackHeader();

        // C. CogPackerPriv_GetHeaderErrorValue returns error code (COGONBUS_ERROR_VALUE_SENSOR) fore some wheels.
        WrapCogPackerPriv_InitPackState_Expect(&State, CogPackerPriv.PackHeader[WriteBufferIndex]);
        WrapCogPackerPriv_InitPackState_IgnoreArg_State();

        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            if (WheelIndex == ND_FR)
            {
                WrapCogPackerPriv_GetHeaderErrorValue_ExpectAndReturn(WheelIndex, COGONBUS_ERROR_VALUE_SENSOR);
                WrapCogPackerPriv_Pack_Expect(&State, COGONBUS_ERROR_VALUE_SENSOR, 8U);
                WrapCogPackerPriv_Pack_IgnoreArg_State();
            }
            else
            {
                WrapCogPackerPriv_GetHeaderErrorValue_ExpectAndReturn(WheelIndex, 0U);
                WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.NoCogsNow[WheelIndex], 8U);
                WrapCogPackerPriv_Pack_IgnoreArg_State();
            }
        }
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.PackingShift, 4U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            WrapCogPackerPriv_Pack_Expect(&State, CogPackerPriv.PackingBits, 4U);
            WrapCogPackerPriv_Pack_IgnoreArg_State();
        }

        // Execute
        CogPackerPriv_PackHeader();
    }
}

void SUT_CogPackerPriv_GetHeaderErrorValue(void)
{
    UINT8 HeaderErrorValue;
    UINT8 WheelIndex;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        // A. No errors.
        CogPackerPriv.SensorError = 0U;
        CogPackerPriv.BufferError = 0U;

        HeaderErrorValue = CogPackerPriv_GetHeaderErrorValue(WheelIndex);

        TEST_ASSERT_EQUAL_UINT8(0U, HeaderErrorValue);

        // B. Errors on other wheels.
        CogPackerPriv.SensorError = 0b1111U;
        CogPackerPriv.BufferError = 0b1111U;
        ND_CLEAR_BIT(CogPackerPriv.SensorError, WheelIndex);
        ND_CLEAR_BIT(CogPackerPriv.BufferError, WheelIndex);

        HeaderErrorValue = CogPackerPriv_GetHeaderErrorValue(WheelIndex);

        TEST_ASSERT_EQUAL_UINT8(0U, HeaderErrorValue);

        // C. BufferError.
        CogPackerPriv.SensorError = 0U;
        CogPackerPriv.BufferError = 0U;
        ND_SET_BIT(CogPackerPriv.BufferError, WheelIndex);

        HeaderErrorValue = CogPackerPriv_GetHeaderErrorValue(WheelIndex);

        TEST_ASSERT_EQUAL_UINT8(COGONBUS_ERROR_VALUE_BUFFER, HeaderErrorValue);

        // D. SensorError. Also check that SensorError has priority over buffer error.
        CogPackerPriv.SensorError = 0U;
        ND_SET_BIT(CogPackerPriv.SensorError, WheelIndex);

        HeaderErrorValue = CogPackerPriv_GetHeaderErrorValue(WheelIndex);

        TEST_ASSERT_EQUAL_UINT8(COGONBUS_ERROR_VALUE_SENSOR, HeaderErrorValue);
    }
}

void SUT_CogPackerPriv_CalcPackingShift(void)
{
    UINT32 MaxAbsDeltaDeltaTic;
    UINT32 MaxAbsDeltaDeltaTicPacked;
    UINT8 PackingShift;
    // COG_PACKER_OUTPUT_MAX_PACKINGSHIFT
    UINT8 MaxPackingShift = 15U;

    // A. MaxAbsDeltaDeltaTicPacked = 0
    MaxAbsDeltaDeltaTic       = 0UL;
    MaxAbsDeltaDeltaTicPacked = 0UL;

    PackingShift = CogPackerPriv_CalcPackingShift(MaxAbsDeltaDeltaTic, MaxAbsDeltaDeltaTicPacked);

    TEST_ASSERT_EQUAL_MESSAGE(MaxPackingShift, PackingShift, "CogPackerPriv_CalcPackingShift returned wrong packing shift.");

    // B. 1-step shift is possible.
    MaxAbsDeltaDeltaTic       = 7UL;
    MaxAbsDeltaDeltaTicPacked = 6UL;

    PackingShift = CogPackerPriv_CalcPackingShift(MaxAbsDeltaDeltaTic, MaxAbsDeltaDeltaTicPacked);

    TEST_ASSERT_EQUAL_MESSAGE(PackingShift, 1U, "CogPackerPriv_CalcPackingShift returned wrong packing shift.");

    // C. Maximum shift is possible.
    MaxAbsDeltaDeltaTic       = 4294967200UL;
    MaxAbsDeltaDeltaTicPacked = 1UL;

    PackingShift = CogPackerPriv_CalcPackingShift(MaxAbsDeltaDeltaTic, MaxAbsDeltaDeltaTicPacked);

    TEST_ASSERT_EQUAL_MESSAGE(MaxPackingShift, PackingShift, "CogPackerPriv_CalcPackingShift returned wrong packing shift.");

    // D. No shift is possible.
    MaxAbsDeltaDeltaTic       = 1UL;
    MaxAbsDeltaDeltaTicPacked = 1UL;

    PackingShift = CogPackerPriv_CalcPackingShift(MaxAbsDeltaDeltaTic, MaxAbsDeltaDeltaTicPacked);

    TEST_ASSERT_EQUAL_MESSAGE(PackingShift, 0U, "CogPackerPriv_CalcPackingShift returned wrong packing shift.");
}

void SUT_CogPackerPriv_GetMaxAbsDeltaDeltaTic(void)
{
    UINT16 MaxAbsDeltaDeltaTic;

    // A. No sensor errors.
    CogPackerPriv.SensorError = 0U;

    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel_ExpectAndReturn(ND_FL, 15U);
    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel_ExpectAndReturn(ND_FR, 23U);
    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel_ExpectAndReturn(ND_RL, 12U);
    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel_ExpectAndReturn(ND_RR, 28U);

    MaxAbsDeltaDeltaTic = CogPackerPriv_GetMaxAbsDeltaDeltaTic();

    TEST_ASSERT_EQUAL_UINT16(28U, MaxAbsDeltaDeltaTic);

    // B. One wheel has sensor error.
    ND_SET_BIT(CogPackerPriv.SensorError, ND_FR);

    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel_ExpectAndReturn(ND_FL, 15U);
    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel_ExpectAndReturn(ND_RL, 12U);
    WrapCogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel_ExpectAndReturn(ND_RR, 28U);

    MaxAbsDeltaDeltaTic = CogPackerPriv_GetMaxAbsDeltaDeltaTic();

    TEST_ASSERT_EQUAL_UINT16(28U, MaxAbsDeltaDeltaTic);

    // C. All wheels has sensor error.
    CogPackerPriv.SensorError = 0b1111;

    MaxAbsDeltaDeltaTic = CogPackerPriv_GetMaxAbsDeltaDeltaTic();

    TEST_ASSERT_EQUAL_UINT16(0U, MaxAbsDeltaDeltaTic);
}

void SUT_CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel(void)
{
    UINT16 MaxAbsDeltaDeltaTic;
    UINT8 WheelIndex = ND_FL;

    // A. Test with empty buffer.
    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 0U;
    CogPackerPriv.NoCogsNow[WheelIndex]                   = 0U;

    MaxAbsDeltaDeltaTic = CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel(WheelIndex);
    TEST_ASSERT_EQUAL_MESSAGE(0, MaxAbsDeltaDeltaTic,
                              "The CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel() does not give zero for empty buffer.");

    // B. Test with buffer too short to calculate DeltaDeltaTic.
    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 2U;
    CogPackerPriv.NoCogsNow[WheelIndex]                   = 2U;

    CogPackerPriv_LockCounters();
    MaxAbsDeltaDeltaTic = CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel(WheelIndex);
    TEST_ASSERT_EQUAL_MESSAGE(0, MaxAbsDeltaDeltaTic,
                              "The CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel() does not give zero for too short buffer.");

    // C. Test for correct value of MaxAbsDeltaDeltaTic.
    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex]   = 0U;
    CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = 0U;
    CogPackerPriv.NoCogsNow[WheelIndex]                   = 0;

    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
    CogPackerPriv_RegisterCog(WheelIndex, 0); // To make the first tic in the buffer be 0.
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(1U, COGONBUS_BUFFER_LENGTH, 2U);
    CogPackerPriv_RegisterCog(WheelIndex, 100); // DeltaTic      = 100
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(2U, COGONBUS_BUFFER_LENGTH, 3U);
    CogPackerPriv_RegisterCog(WheelIndex, 200 + 10); // DeltaDeltaTic = +10
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(3U, COGONBUS_BUFFER_LENGTH, 4U);
    CogPackerPriv_RegisterCog(WheelIndex, 300 + 5); // DeltaDeltaTic = -15
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(4U, COGONBUS_BUFFER_LENGTH, 5U);
    CogPackerPriv_RegisterCog(WheelIndex, 400 - 7); // DeltaDeltaTic = -7
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(5U, COGONBUS_BUFFER_LENGTH, 6U);
    CogPackerPriv_RegisterCog(WheelIndex, 500 - 2); // DeltaDeltaTic = +17
    CogPackerPriv_LockCounters();

    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(1U, COGONBUS_BUFFER_LENGTH, 2U);

    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(10, 10);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(2U, COGONBUS_BUFFER_LENGTH, 3U);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(-15, -15);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(3U, COGONBUS_BUFFER_LENGTH, 4U);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(-7, -7);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(4U, COGONBUS_BUFFER_LENGTH, 5U);
    WrapCogPackerPriv_NormalizeDeltaDeltaTic_ExpectAndReturn(17, 17);
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(5U, COGONBUS_BUFFER_LENGTH, 6U);

    MaxAbsDeltaDeltaTic = CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel(WheelIndex);

    TEST_ASSERT_EQUAL_MESSAGE(17, MaxAbsDeltaDeltaTic,
                              "The CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel() does not give the maximum value in the buffer.");
}

void SUT_CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(void)
{
    UINT32 CalcMax;
    UINT16 NumberOfCogsPacked;
    UINT8 TotalNoOfLeadingCogs;

    // A. One bit per packed cog. (Only sign bit)
    CogPackerPriv.MaxAbsDeltaDeltaTic = (1U << 13U) - 1U;
    TotalNoOfLeadingCogs              = 8;
    NumberOfCogsPacked                = 3488;

    WrapCogPackerPriv_GetBits_ExpectAndReturn((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic, 0U);
    CalcMax = CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(TotalNoOfLeadingCogs, NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_MESSAGE(0U, CogPackerPriv.PackingBits,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() calculted wrong value for PackingBits.");
    TEST_ASSERT_EQUAL_MESSAGE(0U, CalcMax,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() return incorrect maximum DeltaDeltaTic size.");

    // B. Two bits per packed cog. (Sign bit + one value bit)
    CogPackerPriv.MaxAbsDeltaDeltaTic = (1U << 13U) - 1U;
    TotalNoOfLeadingCogs              = 8;
    NumberOfCogsPacked                = 1744;

    WrapCogPackerPriv_GetBits_ExpectAndReturn((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic, 1U);
    CalcMax = CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(TotalNoOfLeadingCogs, NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_MESSAGE(1U, CogPackerPriv.PackingBits,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() calculted wrong value for PackingBits.");
    TEST_ASSERT_EQUAL_MESSAGE(1U, CalcMax,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() return incorrect maximum DeltaDeltaTic size.");

    // C. Six bits per packed cog. (Sign bit + five value bits)
    // but packing shift lower due to not needed.
    CogPackerPriv.MaxAbsDeltaDeltaTic = (1U << 6U) - 1U;
    TotalNoOfLeadingCogs              = 8;
    NumberOfCogsPacked                = 581;

    WrapCogPackerPriv_GetBits_ExpectAndReturn((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic, 5U);
    CalcMax = CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(TotalNoOfLeadingCogs, NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_MESSAGE(5U, CogPackerPriv.PackingBits,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() calculted wrong value for PackingBits.");
    TEST_ASSERT_EQUAL_MESSAGE(31, CalcMax,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() return incorrect maximum DeltaDeltaTic size.");

    // C.2 Six bits per packed cog. (Sign bit + five value bits)
    // but packing shift lower due to not needed.
    CogPackerPriv.MaxAbsDeltaDeltaTic = (1U << 4U) - 1U;
    TotalNoOfLeadingCogs              = 8;
    NumberOfCogsPacked                = 581;

    WrapCogPackerPriv_GetBits_ExpectAndReturn((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic, 4U);
    CalcMax = CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(TotalNoOfLeadingCogs, NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_MESSAGE(4U, CogPackerPriv.PackingBits,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() calculted wrong value for PackingBits.");
    TEST_ASSERT_EQUAL_MESSAGE(31, CalcMax,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() return incorrect maximum DeltaDeltaTic size.");

    // D.1 16 bits per packed cog. (Sign bit + 15 value bits)
    CogPackerPriv.MaxAbsDeltaDeltaTic = (1U << 15U) - 1U; // 15 bits
    TotalNoOfLeadingCogs              = 8;
    NumberOfCogsPacked                = 218;

    WrapCogPackerPriv_GetBits_ExpectAndReturn((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic, 15U);
    CalcMax = CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(TotalNoOfLeadingCogs, NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_MESSAGE(15U, CogPackerPriv.PackingBits,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() calculted wrong value for PackingBits.");
    TEST_ASSERT_EQUAL_MESSAGE(32767, CalcMax,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() return incorrect maximum DeltaDeltaTic size.");

    // D.2 16 bits per packed cog. (Sign bit + 15 value bits)
    // but packing shift lower due to not needed.
    CogPackerPriv.MaxAbsDeltaDeltaTic = (1U << 4U); // 5 bits
    TotalNoOfLeadingCogs              = 8;
    NumberOfCogsPacked                = 218;

    WrapCogPackerPriv_GetBits_ExpectAndReturn((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic, 5U);
    CalcMax = CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(TotalNoOfLeadingCogs, NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_MESSAGE(5U, CogPackerPriv.PackingBits,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() calculted wrong value for PackingBits.");
    TEST_ASSERT_EQUAL_MESSAGE(32767, CalcMax,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() return incorrect maximum DeltaDeltaTic size.");

    // E. More than max bits per packed cog.
    CogPackerPriv.MaxAbsDeltaDeltaTic = (1U << 15U); // 15 bits
    TotalNoOfLeadingCogs              = 8;
    NumberOfCogsPacked                = 193;

    WrapCogPackerPriv_GetBits_ExpectAndReturn((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic, COGONBUS_PACKING_MAX_SHIFT);
    CalcMax = CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(TotalNoOfLeadingCogs, NumberOfCogsPacked);
    TEST_ASSERT_EQUAL_MESSAGE(COGONBUS_PACKING_MAX_SHIFT, CogPackerPriv.PackingBits,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() calculted wrong value for PackingBits.");
    TEST_ASSERT_EQUAL_MESSAGE(32767, CalcMax,
                              "CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked() return incorrect maximum DeltaDeltaTic size.");
}

void SUT_CogPackerPriv_NormalizeDeltaDeltaTic(void)
{
    INT16 DeltaDeltaTic_Return;
    UINT16 DeltaDeltaTic;

    // Test so the DeltaDeltaTic will be rewrapped
    DeltaDeltaTic        = (((UINT32) 65536) >> 1U);
    DeltaDeltaTic_Return = CogPackerPriv_NormalizeDeltaDeltaTic(DeltaDeltaTic);

    TEST_ASSERT_EQUAL_MESSAGE(-32768, DeltaDeltaTic_Return,
                              "CogPackerPriv_NormalizeDeltaDeltaTic() return incorrect value on the DeltaDeltaTic after wrapping.");

    // Test that it does not rewrap when it does not need too
    DeltaDeltaTic        = 200;
    DeltaDeltaTic_Return = CogPackerPriv_NormalizeDeltaDeltaTic(DeltaDeltaTic);

    TEST_ASSERT_EQUAL_MESSAGE(DeltaDeltaTic, DeltaDeltaTic_Return,
                              "CogPackerPriv_NormalizeDeltaDeltaTic() return incorrect value on the DeltaDeltaTic.");
}

void SUT_CogPackerPriv_BufferFlooded(void)
{
    UINT8 WheelIndex;

    // A. Normal call. No flooded buffer
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 100U;
    }

    TEST_ASSERT_EQUAL_MESSAGE(ND_FALSE, CogPackerPriv_BufferFlooded(), "CogPackerPriv_BufferFlooded return incorrect value.");

    // B. FL buffer could be flooded.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 100U;
    }

    CogPackerPriv.NoCogsNow[ND_FL] = 196U;

    TEST_ASSERT_EQUAL_MESSAGE(ND_TRUE, CogPackerPriv_BufferFlooded(), "CogPackerPriv_BufferFlooded return incorrect value.");

    // C. FR buffer could be flooded.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 100U;
    }

    CogPackerPriv.NoCogsNow[ND_FR] = 196U;

    TEST_ASSERT_EQUAL_MESSAGE(ND_TRUE, CogPackerPriv_BufferFlooded(), "CogPackerPriv_BufferFlooded return incorrect value.");

    // D. RL buffer could be flooded.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 100U;
    }

    CogPackerPriv.NoCogsNow[ND_RL] = 196U;

    TEST_ASSERT_EQUAL_MESSAGE(ND_TRUE, CogPackerPriv_BufferFlooded(), "CogPackerPriv_BufferFlooded return incorrect value.");

    // E. RR buffer could be flooded.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 100U;
    }

    CogPackerPriv.NoCogsNow[ND_RR] = 196U;

    TEST_ASSERT_EQUAL_MESSAGE(ND_TRUE, CogPackerPriv_BufferFlooded(), "CogPackerPriv_BufferFlooded return incorrect value.");

    // F. All buffers could be flooded.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = 196U;
    }

    TEST_ASSERT_EQUAL_MESSAGE(ND_TRUE, CogPackerPriv_BufferFlooded(), "CogPackerPriv_BufferFlooded return incorrect value.");
}

void SUT_CogPackerPubl_Initialize(void)
{
    CogPackerPriv.ExecutionSlot   = 1U;
    CogPackerPriv.SensorError     = 1U;
    CogPackerPriv.SequenceCounter = 1U;

    CogPackerPubl_Initialize();

    TEST_ASSERT_EQUAL_UINT8_MESSAGE(COGPACKER_LAST_SLOT, CogPackerPriv.ExecutionSlot,
                                    "CogPackerPubl_Initialize() did not set ExecutionSlot correctly.");
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(0U, CogPackerPriv.SensorError,
                                    "CogPackerPubl_Initialize() did not set SensorError correctly. ");
    TEST_ASSERT_EQUAL_UINT8_MESSAGE(COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE, CogPackerPriv.SequenceCounter,
                                    "CogPackerPubl_Initialize() ");
}

void SUT_CogPackerPubl_GetExecutionSlot(void)
{
    CogPackerPriv.ExecutionSlot = 3;

    TEST_ASSERT_EQUAL_MESSAGE(CogPackerPubl_GetExecutionSlot(), 3, "Incorrect execution slot.");
}

void SUT_CogPackerPubl_GetWheelCogBuffer(void)
{
    UINT8* CogWheelBuffer = NULL;
    UINT8 WheelIndex      = 0;
    TIC TicData;

    // Create buffer
    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = 0U;
    CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]      = 0U;
    TicData                                               = 32;
    WrapCogPackerPriv_IncrementCircularBufferPointer_ExpectAndReturn(0U, COGONBUS_BUFFER_LENGTH, 1U);
    CogPackerPriv_RegisterCog(WheelIndex, TicData);

    // Test pointer value
    CogWheelBuffer = CogPackerPubl_GetWheelCogBuffer(WheelIndex);
    TEST_ASSERT_EQUAL_MESSAGE(CogWheelBuffer[0], 32, "The CogPackerPubl_GetWheelCogBuffer does not give the correct value. ");

    // Test pointer address
    CogWheelBuffer = CogPackerPubl_GetWheelCogBuffer(0U);
    TEST_ASSERT_EQUAL(CogWheelBuffer, CogPackerPriv.WheelCogBuffer.Buffer[0U]);

    CogWheelBuffer = CogPackerPubl_GetWheelCogBuffer(1U);
    TEST_ASSERT_EQUAL(CogWheelBuffer, CogPackerPriv.WheelCogBuffer.Buffer[1U]);

    CogWheelBuffer = CogPackerPubl_GetWheelCogBuffer(2U);
    TEST_ASSERT_EQUAL(CogWheelBuffer, CogPackerPriv.WheelCogBuffer.Buffer[2U]);

    CogWheelBuffer = CogPackerPubl_GetWheelCogBuffer(3U);
    TEST_ASSERT_EQUAL(CogWheelBuffer, CogPackerPriv.WheelCogBuffer.Buffer[3U]);
}

void SUT_CogPackerPubl_GetWheelCogBufferCounter(void)
{
    UINT8 WheelIndex = 0;
    UINT8 Counter    = 0;

    CogPackerPriv.WheelCogBuffer.Counter[WheelIndex] = 42U;
    Counter                                          = CogPackerPubl_GetWheelCogBufferCounter(WheelIndex);

    TEST_ASSERT_EQUAL_MESSAGE(Counter, CogPackerPriv.WheelCogBuffer.Counter[WheelIndex],
                              "CogPackerPubl_GetWheelCogBufferCounter does not return the correct wheel cog buffer counter!");
}

void SUT_CogPackerPubl_GetSequenceCounter(void)
{
    UINT8 SequenceCounter = 0;

    CogPackerPriv.SequenceCounter = 2U;
    SequenceCounter               = CogPackerPubl_GetSequenceCounter();

    TEST_ASSERT_EQUAL_MESSAGE(SequenceCounter, CogPackerPriv.SequenceCounter,
                              "CogPackerPubl_GetSequenceCounter does not return the correct value.");
}

void SUT_CogPackerPubl_GetSensorError(void)
{
    UINT8 SensorError = 0;

    CogPackerPriv.SensorError = 2U;
    SensorError               = CogPackerPubl_GetSensorError();

    TEST_ASSERT_EQUAL_MESSAGE(SensorError, CogPackerPriv.SensorError,
                              "CogPackerPubl_GetSensorError does not return the correct value. ");
}

void SUT_CogPackerPubl_GetBufferError(void)
{
    UINT8 BufferError = 0;

    CogPackerPriv.BufferError = 7U;
    BufferError               = CogPackerPubl_GetBufferError();

    TEST_ASSERT_EQUAL_MESSAGE(BufferError, CogPackerPriv.BufferError,
                              "CogPackerPubl_GetBufferError does not return the correct value. ");
}

void SUT_CogPackerPubl_GetPackingShift(void)
{
    UINT8 PackingShift = 0;

    CogPackerPriv.PackingShift = 8U;
    PackingShift               = CogPackerPubl_GetPackingShift();

    TEST_ASSERT_EQUAL_MESSAGE(CogPackerPriv.PackingShift, PackingShift,
                              "CogPackerPubl_GetÅackingShift does not return the correct value. ");
}

void SUT_CogPackerDebug_GetNoCogsNow(void)
{
    UINT8 NoCogsNow                               = 0U;
    UINT8 WheelIndex                              = 0U;
    const UINT8 ExpectedNoCogsNow[ND_WHEEL_COUNT] = {9U, 17U, 25U, 33U};

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.NoCogsNow[WheelIndex] = ExpectedNoCogsNow[WheelIndex];
        NoCogsNow                           = CogPackerDebug_GetNoCogsNow(WheelIndex);

        TEST_ASSERT_EQUAL_MESSAGE(ExpectedNoCogsNow[WheelIndex], NoCogsNow,
                                  "CogPackerDebug_GetNoCogsNow does not return the correct value.");
    }
}

void SUT_CogPackerDebug_GetPackingBits(void)
{
    UINT8 PackingBits = 0U;

    CogPackerPriv.PackingBits = 5U;
    PackingBits               = CogPackerDebug_GetPackingBits();

    TEST_ASSERT_EQUAL_MESSAGE(CogPackerPriv.PackingBits, PackingBits,
                              "CogPackerDebug_GetPackingBits does not return the correct value.");
}

void SUT_CogPackerPubl_GetWssMsg(void)
{
    UINT16 ByteIndex;
    UINT16 ReadIndex;
    UINT8 MessageIndex;
    UINT8 RandomHeader[COGONBUS_HEADER_SIZE];
    UINT8 RandomData[COGONBUS_DATA_SIZE];

    WrapCogPackerPubl_GetReadBufferIndex_IgnoreAndReturn(0U); // Always use BufferIndex 0.
    for (ByteIndex = 0U; ByteIndex < (UINT16) COGONBUS_HEADER_SIZE; ByteIndex++)
    {
        RandomHeader[ByteIndex]                 = (UINT8) rand();
        CogPackerPriv.PackHeader[0U][ByteIndex] = RandomHeader[ByteIndex];
    }

    for (ByteIndex = 0U; ByteIndex < (UINT16) COGONBUS_DATA_SIZE; ByteIndex++)
    {
        RandomData[ByteIndex]                   = (UINT8) rand();
        CogPackerPriv.PackedData[0U][ByteIndex] = RandomData[ByteIndex];
    }

    // A. Packed data is not available
    CogPackerPriv.SequenceCounter = COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE;

    WrapCogPackerPriv_CreateDataHeader_ExpectAndReturn(0xAB);

    CogPackerPubl_GetWssMsg();

    // The first byte should be what is returned from CogPackerPriv_CreateDataHeader(), which is tested elsewhere.
    TEST_ASSERT_EQUAL_UINT8(0xAB, CogPackerPubl.BusMessage[0]);

    for (ByteIndex = 1U; ByteIndex < (UINT16) CONFIG_COGONBUS_MSG_SIZE; ByteIndex++)
    {
        // The rest of the bytes should be zero.
        TEST_ASSERT_EQUAL_UINT8(0U, CogPackerPubl.BusMessage[ByteIndex]);
    }

    TEST_ASSERT_EQUAL_UINT8(COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE, CogPackerPriv.SequenceCounter);

    // B. Packed data is available
    CogPackerPriv.SequenceCounter = 0U;
    WrapCogPackerPriv_CreateDataHeader_ExpectAndReturn(0xBA);

    CogPackerPubl_GetWssMsg();

    // The first byte should be what is returned from CogPackerPriv_CreateDataHeader(), which is tested elsewhere.
    TEST_ASSERT_EQUAL_UINT8(0xBA, CogPackerPubl.BusMessage[0]);
    TEST_ASSERT(ND_BITS_HIGH(CogPackerPubl.BusMessage[0], COGONBUS_MSG_HEADER_BITS_ERROR));

    // The next 8 bytes should be the header
    ReadIndex = 0U;
    for (ByteIndex = 1U; ByteIndex <= (UINT16) COGONBUS_HEADER_SIZE; ByteIndex++)
    {
        TEST_ASSERT_EQUAL(RandomHeader[ReadIndex], CogPackerPubl.BusMessage[ByteIndex]);
        ReadIndex++;
    }

    // The rest of the message should be the packed data.
    ReadIndex = 0U;
    for (ByteIndex = COGONBUS_HEADER_SIZE + 1U; ByteIndex < (UINT16) CONFIG_COGONBUS_MSG_SIZE; ByteIndex++)
    {
        TEST_ASSERT_EQUAL(RandomData[ReadIndex], CogPackerPubl.BusMessage[ByteIndex]);
        ReadIndex++;
    }

    // The following messages should just contain a sequence counter and packed data
    for (MessageIndex = 1U; MessageIndex < COGONBUS_MSGS_PER_100_MS; MessageIndex++)
    {
        WrapCogPackerPriv_CreateDataHeader_ExpectAndReturn(0xCD);

        CogPackerPubl_GetWssMsg();

        // The first byte should be what is returned from CogPackerPriv_CreateDataHeader(), which is tested elsewhere.
        TEST_ASSERT_EQUAL_UINT8(0xCD, CogPackerPubl.BusMessage[0]);

        // The rest of the message should be the packed data
        for (ByteIndex = 1U; ByteIndex < (UINT16) CONFIG_COGONBUS_MSG_SIZE; ByteIndex++)
        {
            TEST_ASSERT_EQUAL(RandomData[ReadIndex], CogPackerPubl.BusMessage[ByteIndex]);
            ReadIndex++;
        }
    }

    // After COGONBUS_MSGS_PER_100_MS, the sequence counter should be 0 again.
    TEST_ASSERT_EQUAL_UINT8(0U, CogPackerPriv.SequenceCounter);
}
