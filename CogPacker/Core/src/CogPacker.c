/**
 * @addtogroup CogPacker
 * @{
 * @file CogPacker.c
 * @brief This file contains the implementation of the CogPacker.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB, 2020-
 *
 */

#include "CogOnBusDefines.h"
#include "CogPacker.h"
#include "CogPackerPriv.h"
#include "CogPackerSwc.h"
#include "CogPackerConfigTranslator_auto.h"
#include "CogPackerSignals_auto.h"
#include "CogPackerMacros.h"
#include <string.h>

// Variables.
/**
 *  @brief Public variable of the CogPacker module.
 */
typeCogPackerPubl CogPackerPubl;

/**
 *  @brief Private variable of the CogPacker module.
 */
ND_STATIC typeCogPackerPriv CogPackerPriv;


// Lookup table for value -> number of left shifts to set bit 3 (and 0 -> 4).
static const UINT8 ShiftTable[16] = {4U, 3U, 2U, 2U, 1U, 1U, 1U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U};

/**
 *  @brief Initializes the pack state.
 *
 *  Initializes the pack state.
 *
 *  @param[in,out] State         Current pack state.
 *  @param[in]     BlockPtr      Pointer to block to pack/unpack.
 *
 *  @sut SUT_CogPackerPriv_InitPackState()
 */
ND_STATIC void CogPackerPriv_InitPackState(typeCogPackerPackState* State, UINT8* BlockPtr)
{
    // Initialize the pack state.
    State->Ptr    = BlockPtr;
    State->Pos    = 0U;
    State->BitPos = 0U;
}

/**
 *  @brief Initializes the pack state with an initial offset.
 *
 *  Initializes the pack state with an initial offset.
 *
 *  @param[in,out] State         Current pack state.
 *  @param[in]     BlockPtr      Pointer to block to pack/unpack.
 *  @param[in]     Bits          Offset into block in bits.
 *
 *  @sut SUT_CogPackerPriv_InitPackStateWithOffset()
 */
ND_STATIC void CogPackerPriv_InitPackStateWithOffset(typeCogPackerPackState* State, UINT8* BlockPtr, UINT16 Bits)
{
    // Initialize the pack state.
    State->Ptr = BlockPtr;
    if (Bits > 0U)
    {
        State->Pos    = Bits >> 3U; // Divide by 8.
        State->BitPos = (UINT8) (Bits % 8U);
    }
    else
    {
        State->Pos    = 0U;
        State->BitPos = 0U;
    }
}

/**
 *  @brief Pack a single Value using Bits bits in the data.
 *
 *  Pack a single Value using Bits bits in the data.
 *
 *  @param[in,out] State         Current pack state.
 *  @param[in]     InValue       Value to pack.
 *  @param[in]     InBits        Number of bits to pack.
 *
 *  @sut SUT_CogPackerPriv_Pack()
 *  @sut SUT_CogPackerPriv_Pack_With_Existing_Data_in_Buffer()
 */
ND_STATIC void CogPackerPriv_Pack(typeCogPackerPackState* State, const UINT32 InValue, const UINT8 InBits)
{
    // Local variables.
    UINT8 Done = 0U;
    UINT8 BitsToCopy;
    UINT8 StoreThis;
    UINT32 Value = InValue;
    UINT8 Bits   = InBits;

    while (Done == 0U)
    {
        BitsToCopy = (UINT8) (((UINT8) 8U) - State->BitPos);

        // If the byte holds enough bits, then stop!
        if (BitsToCopy >= Bits)
        {
            BitsToCopy = Bits;
            Done       = 1U;
        }

        if (BitsToCopy < ((UINT8) 8U))
        {
            // Mask out the lowest BitsToCopy bits of Value.
            UINT8 BitMask = (UINT8) (1U << BitsToCopy);
            BitMask--;
            StoreThis = ((UINT8) Value) & BitMask;

            // Shift the values to be copied to the correct bit position. Do the same with the bit mask.
            StoreThis <<= State->BitPos;
            BitMask <<= State->BitPos;

            // Or in the existing data that was not written to.
            StoreThis |= (State->Ptr[State->Pos] & (~BitMask));
        }
        else
        {
            StoreThis = ((UINT8) Value);
        }

        // Remove copied bits.
        if (Done == 0U)
        {
            Value >>= BitsToCopy;
            Bits -= BitsToCopy;
        }

        // Store the data.
        State->Ptr[State->Pos] = StoreThis;

        // Update bit counters and positions.
        if ((BitsToCopy < ((UINT8) 8U)) && (Done == ((UINT8) 1U)))
        {
            State->BitPos += BitsToCopy;
        }
        else
        {
            State->BitPos = 0U;
            State->Pos += (UINT8) 1U;
        }
    }
}

/**
 *  @brief Shift down argument until highest 16 bits are zero.
 *
 *  Shift down argument until highest 16 bits are zero.
 *
 *  @return          Number of shifts needed.
 *  @param[in,out] X Operand.
 *
 *  @sut SUT_CogPackerPriv_DownShift16()
 */
ND_STATIC UINT8 CogPackerPriv_DownShift16(UINT32* X)
{
    // Local variables.
    UINT8 N = 0U;
    UINT8 Ne;

    if ((*X & 0xFF000000U) != 0U)
    {
        N += (UINT8) 8U;
        *X >>= 8;
    }
    if ((*X & 0x00F00000U) != 0U)
    {
        N += (UINT8) 4U;
        *X >>= 4;
    }
    Ne = (UINT8) 4U - ShiftTable[*X >> 16];
    N += (UINT8) Ne;
    *X >>= Ne;

    return N;
}

/**
 *  @brief Shift up argument until highest bit is set.
 *
 *  Shift up argument until highest bit is set.
 *
 *  @return          Number of shifts needed.
 *  @param[in,out] X Operand.
 *
 *  @sut SUT_CogPackerPriv_UpShiftMax16()
 */
ND_STATIC UINT8 CogPackerPriv_UpShiftMax16(UINT16* X)
{
    // Local variables.
    UINT8 N = 0U;
    UINT8 Ne;

    if ((*X & (UINT16) 0xFF00U) == (UINT16) 0U)
    {
        N += (UINT8) 8U;
        *X <<= 8;
    }
    if ((*X & (UINT16) 0xF000U) == (UINT16) 0U)
    {
        N += (UINT8) 4U;
        *X <<= 4;
    }
    Ne = ShiftTable[*X >> (16 - 4)];
    N += Ne;
    *X = (UINT16) ((UINT32) *X << Ne);

    return N;
}

/**
 *  @brief Compute the number of bits of the magnitude of an integer.
 *
 *  Compute the number of bits of the magnitude of an integer.
 *
 *  @return      Number of bits.
 *  @param[in]   X Operand.
 *
 *  @sut SUT_CogPackerPriv_GetBits()
 */
ND_STATIC UINT8 CogPackerPriv_GetBits(const INT32 X)
{
    UINT32 Y = (UINT32) X;
    UINT8 N  = 0U;

    // Remove the sign.
    if (X < 0)
    {
        Y = (Y ^ 0xFFFFFFFFU) + 1U;
    }

    // Compute the number of bits.
    if (Y > (UINT32) UINT16_MAX)
    {
        N = CogPackerPriv_DownShift16(&Y) + 16U;
    }
    else
    {
        UINT16 YY = (UINT16) Y;
        N         = 16U - CogPackerPriv_UpShiftMax16(&YY);
    }

    return N;
}

/**
 *  @brief Increment circular buffer pointer.
 *
 *  Increment circular buffer pointer. Wrap to 0 at BufferSize.
 *
 *  @return                   Updated pointer value.
 *  @param[in] PointerValue   Current pointer value.
 *  @param[in] BufferSize     Size of the circular buffer.
 *
 *  @sut SUT_CogPackerPriv_IncrementCircularBufferPointer()
 */
ND_STATIC UINT16 CogPackerPriv_IncrementCircularBufferPointer(UINT16 PointerValue, UINT16 BufferSize)
{
    PointerValue++;

    if (PointerValue >= BufferSize)
    {
        PointerValue = 0U;
    }

    return PointerValue;
}

/**
 *  @brief Decrement circular buffer pointer.
 *
 *  Decrement circular buffer pointer. Wrap to BufferSize-1 after 0.
 *
 *  @return                   Updated pointer value.
 *  @param[in] PointerValue   Current pointer value.
 *  @param[in] BufferSize     Size of the circular buffer.
 *
 *  @sut SUT_CogPackerPriv_DecrementCircularBufferPointer()
 */
ND_STATIC UINT16 CogPackerPriv_DecrementCircularBufferPointer(UINT16 PointerValue, UINT16 BufferSize)
{
    if (PointerValue == 0U)
    {
        PointerValue = BufferSize;
    }

    PointerValue--;

    return PointerValue;
}

/**
 *  @brief Compute Value >> ShiftFactor with rounding.
 *
 *  Compute Value >> ShiftFactor with rounding.
 *
 *  @return                Down-shifted value.
 *  @param[in] Value       Value to down shift.
 *  @param[in] ShiftFactor Shift factor to use.
 *
 *  @sut SUT_CogPackerPriv_I32RightShift()
 */
ND_STATIC INT32 CogPackerPriv_I32RightShift(const INT32 Value, const UINT8 ShiftFactor)
{
    // Local variables.
    INT32 Output = Value;
    UINT32 TmpVar;

    if (ShiftFactor > ((UINT8) 0U))
    {
        if (Value < 0)
        {
            Output = -Output; // >= 0 by construction.
        }

        TmpVar = (UINT32) Output;
        TmpVar >>= (ShiftFactor - ((UINT8) 1U));
        TmpVar += 1U;
        TmpVar >>= 1;
        Output = (INT32) TmpVar;

        if (Value < 0)
        {
            Output = -((INT32) Output);
        }
    }

    return Output;
}

/**
 *  @brief Compute Value << ShiftFactor.
 *
 *  Compute Value << ShiftFactor. The purpose with this function is to
 *  ensure that signed shifts becomes the same as for X86 on all target
 *  platforms.
 *
 *  @return                Up-shifted value.
 *  @param[in] Value       Value to up shift.
 *  @param[in] ShiftFactor Shift factor to use.
 *
 *  @sut SUT_CogPackerPriv_X86LeftShift()
 */
ND_STATIC INT32 CogPackerPriv_X86LeftShift(const INT32 Value, const UINT8 ShiftFactor)
{
    // Local variables.
    INT32 Output = Value;
    UINT32 TmpVar;

    if (Value < 0)
    {
        Output = -Output; // >= 0 by construction.
    }

    TmpVar = (UINT32) Output;
    TmpVar <<= ShiftFactor;
    Output = (INT32) TmpVar;

    if (Value < 0)
    {
        Output = -((INT32) Output);
    }

    return Output;
}

/**
 *  @brief Process the incoming cogs.
 *
 *  Process the incoming cogs.
 *
 *  @sut SUT_CogPackerPriv_ProcessCogsFromRte()
 */
ND_STATIC void CogPackerPriv_ProcessCogsFromRte(void)
{
    const TIC* Cogs;
    UINT8 CogCount;
    UINT8 Counter;
    UINT8 Status;

    // Process tics for FL
    Cogs     = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_FL();
    CogCount = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_FL();
    Status   = COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_FL();
    if (Status == 1U)
    {
        ND_SET_BIT(CogPackerPriv.WheelCogBuffer.SensorError, ND_FL);
    }
    for (Counter = 0U; Counter < CogCount; Counter++)
    {
        CogPackerPriv_RegisterCog(ND_FL, COGPACKER_PRIV_CONVERT_COG(Cogs[Counter]));
    }

    // Process tics for FR
    Cogs     = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_FR();
    CogCount = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_FR();
    Status   = COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_FR();
    if (Status == 1U)
    {
        ND_SET_BIT(CogPackerPriv.WheelCogBuffer.SensorError, ND_FR);
    }
    for (Counter = 0U; Counter < CogCount; Counter++)
    {
        CogPackerPriv_RegisterCog(ND_FR, COGPACKER_PRIV_CONVERT_COG(Cogs[Counter]));
    }

    // Process tics for RL
    Cogs     = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_RL();
    CogCount = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_RL();
    Status   = COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_RL();
    if (Status == 1U)
    {
        ND_SET_BIT(CogPackerPriv.WheelCogBuffer.SensorError, ND_RL);
    }
    for (Counter = 0U; Counter < CogCount; Counter++)
    {
        CogPackerPriv_RegisterCog(ND_RL, COGPACKER_PRIV_CONVERT_COG(Cogs[Counter]));
    }

    // Process tics for RR
    Cogs     = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_RR();
    CogCount = COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_RR();
    Status   = COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_RR();
    if (Status == 1U)
    {
        ND_SET_BIT(CogPackerPriv.WheelCogBuffer.SensorError, ND_RR);
    }
    for (Counter = 0U; Counter < CogCount; Counter++)
    {
        CogPackerPriv_RegisterCog(ND_RR, COGPACKER_PRIV_CONVERT_COG(Cogs[Counter]));
    }
}

/**
 *  @brief Register a cog to the input buffer.
 *
 *  Register a cog to the input buffer.
 *
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *  @param[in] TicData    Tic data.
 *
 *  @sut SUT_CogPackerPriv_RegisterCog()
 */
ND_STATIC
void CogPackerPriv_RegisterCog(const UINT8 WheelIndex, const COG_TIC_TYPE TicData)
{
    CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][CogPackerPriv.WheelCogBuffer.Counter[WheelIndex]] = TicData;

    CogPackerPriv.WheelCogBuffer.Counter[WheelIndex] = (UINT8) CogPackerPriv_IncrementCircularBufferPointer(
        CogPackerPriv.WheelCogBuffer.Counter[WheelIndex], COGONBUS_BUFFER_LENGTH);

    // If buffer is full then discard first element and set the buffer error flag.
    if (CogPackerPriv.WheelCogBuffer.Counter[WheelIndex] == CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex])
    {
        ND_SET_BIT(CogPackerPriv.WheelCogBuffer.BufferError, WheelIndex);
        CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = (UINT8) CogPackerPriv_IncrementCircularBufferPointer(
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex], COGONBUS_BUFFER_LENGTH);
    }
}


/**
 *  @brief Copy cog buffer pointers and calculate the number of cogs to process
 *  this cycle.
 *
 *  Copy cog buffer pointers and calculate the number of cogs to process
 *  this cycle.
 *
 *  @sut SUT_CogPackerPriv_LockCounters()
 */
ND_STATIC void CogPackerPriv_LockCounters(void)
{
    UINT8 WheelIndex;
    INT16 Count;

    // Find buffer indices to latest recorded cogs, and determine the
    // number of cogs to process.
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex] = CogPackerPriv.WheelCogBuffer.Counter[WheelIndex];

        Count = (INT16) CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex];
        Count -= ((INT16) CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex]);
        if (Count < 0)
        {
            Count += ((INT16) COGONBUS_BUFFER_LENGTH);
        }
        CogPackerPriv.NoCogsNow[WheelIndex] = (UINT8) Count;
    }
}

/**
 *  @brief Copy errors from CogPackerPriv.WheelCogBuffer to CogPackerPriv
 *
 *  Copy errors from CogPackerPriv.WheelCogBuffer to CogPackerPriv
 *  This is to remember if there was an error with the tics during packing.
 *
 *  @sut SUT_CogPackerPriv_LockErrors()
 */

ND_STATIC void CogPackerPriv_LockErrors(void)
{
    // Remember if there has been a sensor error or buffer error in the last 100 ms.
    CogPackerPriv.SensorError                = CogPackerPriv.WheelCogBuffer.SensorError;
    CogPackerPriv.WheelCogBuffer.SensorError = 0U;

    CogPackerPriv.BufferError                = CogPackerPriv.WheelCogBuffer.BufferError;
    CogPackerPriv.WheelCogBuffer.BufferError = 0U;
}

/**
 *  @brief Create a data header.
 *
 *  Create a one byte data header for the COGONBUS_MSGS_PER_100_MS
 *  bus messages. The data header contains a status bit and a sequence
 *  counter.
 *
 * | Bits  | Content                                      |
 * | :---: | :------------------------------------------- |
 * | 7     | Error flag where a value of 1 means no error |
 * | 0-6   | Sequence/message counter                     |
 *
 * See the cog on bus documentation for further details.
 *
 * @return The message data header value.
 *
 * @sut SUT_CogPackerPriv_CreateDataHeader()
 */
ND_STATIC UINT8 CogPackerPriv_CreateDataHeader(void)
{
    UINT8 DataHeader = COGONBUS_MSG_HEADER_BITS_ERROR;

    if ((CogPackerPriv.SensorError > 0U) || (CogPackerPriv.BufferError > 0U))
    {
        ND_CLEAR_BITS(DataHeader, COGONBUS_MSG_HEADER_BITS_ERROR);
    }

    DataHeader |= (CogPackerPriv.SequenceCounter & ((UINT8) COGONBUS_MSG_HEADER_BITS_COUNTER));

    return DataHeader;
}

/**
 *  @brief Move the cog buffer pointers.
 *
 *  Move the cog buffer pointers.
 *
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPriv_MoveCogBufferPointer()
 */
ND_STATIC void CogPackerPriv_MoveCogBufferPointer(const UINT8 WheelIndex)
{
    CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex];
}

/**
 *  @brief Switch buffers.
 *
 *  Switch buffers.
 *
 *  @sut SUT_CogPackerPriv_SwitchBuffers()
 */
ND_STATIC void CogPackerPriv_SwitchBuffers(void)
{
    CogPackerPriv.BufferIndex = 1U - CogPackerPriv.BufferIndex;
}

/**
 *  @brief Get the write buffer index.
 *
 *  Get the write buffer index.
 *
 *  @return The write buffer index.
 *
 *  @sut SUT_CogPackerPriv_GetWriteBufferIndex()
 */
UINT8 CogPackerPubl_GetWriteBufferIndex(void)
{
    return CogPackerPriv.BufferIndex;
}

/**
 *  @brief Get the read buffer index.
 *
 *  Get the read buffer index.
 *
 *  @return The read buffer index.
 *
 *  @sut SUT_CogPackerPriv_GetReadBufferIndex()
 */
UINT8 CogPackerPubl_GetReadBufferIndex(void)
{
    return 1U - CogPackerPriv.BufferIndex;
}

/**
 *  @brief Calculates the parameters used for packing tics in the next 100ms cycle.
 *
 *  Calculates the parameters used for packing tics in the next 100ms cycle.
 *
 *  @sut SUT_CogPackerPriv_CalculatePackingParameters()
 */
ND_STATIC void CogPackerPriv_CalculatePackingParameters(void)
{
    UINT16 TotalNoOfCogs = 0U;
    UINT8 WheelIndex;

    CogPackerPriv.PackingShift = 0U;

    // Compute the total number of cogs. Also, compute the total number
    // of leading cogs, that is, the number of leading absolute tics and
    // delta tics.
    CogPackerPriv.TotalNoOfLeadingCogs = 0U;
    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        // Only count cogs for wheels that have not had a sensor error
        // in the last 100 ms.
        if (ND_BIT_LOW(CogPackerPriv.SensorError, WheelIndex))
        {
            TotalNoOfCogs += ((UINT16) CogPackerPriv.NoCogsNow[WheelIndex]);
            CogPackerPriv.TotalNoOfLeadingCogs += MIN(CogPackerPriv.NoCogsNow[WheelIndex], 2U);
        }
    }

    // Compute the total number of delta delta tics to pack.
    CogPackerPriv.NumberOfCogsPacked = TotalNoOfCogs - ((UINT16) CogPackerPriv.TotalNoOfLeadingCogs);

    if (CogPackerPriv.NumberOfCogsPacked > 0U)
    {
        // Find the largest absolute value of the delta delta tic.
        CogPackerPriv.MaxAbsDeltaDeltaTic = CogPackerPriv_GetMaxAbsDeltaDeltaTic();

        // Compute the maximum allowed absolute value of the packed delta delta tic.
        CogPackerPriv.MaxAbsDeltaDeltaTicPacked =
            CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(CogPackerPriv.TotalNoOfLeadingCogs, CogPackerPriv.NumberOfCogsPacked);

        // Compute the packing shift.
        CogPackerPriv.PackingShift =
            CogPackerPriv_CalcPackingShift(CogPackerPriv.MaxAbsDeltaDeltaTic, CogPackerPriv.MaxAbsDeltaDeltaTicPacked);
    }

    CogPackerPriv_CalculateTicsPerSlot();
}

/**
 *  @brief Calculates how many tics that are allowed to be processed in each RTE slot.
 *
 *  Calculates how many tics that are allowed to be processed in each RTE slot.
 *
 *  Slot 0..COGPACKER_SECOND_TO_LAST_SLOT gets 2 times the number of tics to pack than COGPACKER_LAST_SLOT to compensate for the
 *  extra work done in COGPACKER_LAST_SLOT for calculating packing parameters etc.
 *
 *  @sut SUT_CogPackerPriv_CalculateTicsPerSlot()
 */
ND_STATIC void CogPackerPriv_CalculateTicsPerSlot(void)
{
    UINT8 WheelIndex;
    UINT16 ChunkSize;
    UINT8 MaxNoCogsNow = 0U;
    UINT8 ChunkDivider = ((UINT8) COGPACKER_NUMBER_OF_SLOTS) * ((UINT8) 2U);
    ChunkDivider--;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        MaxNoCogsNow = MAX(CogPackerPriv.NoCogsNow[WheelIndex], MaxNoCogsNow);
    }

    ChunkSize = MaxNoCogsNow;
    ChunkSize += ((UINT16) ChunkDivider - 1U);
    ChunkSize /= ChunkDivider;

    CogPackerPriv.TicsPerSlot[1U] = (UINT8) ChunkSize;
    CogPackerPriv.TicsPerSlot[0U] = (UINT8) (2U * ChunkSize);
}

/**
 *  @brief Initializes the pack states for each wheel at the correct offset.
 *
 *  Initializes the pack states for each wheel at the correct offset.
 *
 *  @sut SUT_CogPackerPriv_InitPackStates()
 */
ND_STATIC void CogPackerPriv_InitPackStates(void)
{
    UINT16 OffsetBits      = 0U;
    UINT8 WriteBufferIndex = CogPackerPubl_GetWriteBufferIndex();
    UINT8 WheelIndex;

    // WheelIndex 0 data is at the start of the buffer.
    CogPackerPriv_InitPackState(&CogPackerPriv.PackState[ND_FL], CogPackerPriv.PackedData[WriteBufferIndex]);

    // Loop over FL, FR and RL wheels to determine offset in bits for FR, RL and RR wheel.
    for (WheelIndex = 0U; WheelIndex < ND_RR; WheelIndex++)
    {
        UINT8 TicsToPack  = 0U;
        UINT8 LeadingCogs = 0U;

        if (ND_BIT_LOW(CogPackerPriv.SensorError, WheelIndex))
        {
            TicsToPack  = CogPackerPriv.NoCogsNow[WheelIndex];
            LeadingCogs = MIN(TicsToPack, 2U);

            // Leading cogs are packed using 16 bits.
            OffsetBits += ((UINT16) LeadingCogs) * 16U;
            TicsToPack -= LeadingCogs;

            // The delta delta tics are packed with CogPackerPriv.PackingBits + 1 bit for the sign.
            OffsetBits += ((UINT16) TicsToPack) * ((UINT16) CogPackerPriv.PackingBits + 1U);
        }

        CogPackerPriv_InitPackStateWithOffset(&CogPackerPriv.PackState[WheelIndex + 1U], CogPackerPriv.PackedData[WriteBufferIndex],
                                              OffsetBits);
    }
}

/**
 *  @brief Packs the Tic and DeltaTic for each wheel.
 *
 *  Packs the Tic and DeltaTic for each wheel.
 *
 *  @sut SUT_CogPackerPriv_PackLeadingTics()
 */
ND_STATIC void CogPackerPriv_PackLeadingTics(void)
{
    UINT16 DeltaTic;
    UINT8 ReadIndex;
    UINT8 PrevReadIndex;
    UINT8 WheelIndex;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        if (ND_BIT_LOW(CogPackerPriv.SensorError, WheelIndex))
        {
            ReadIndex = CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex];

            // Pack the first absolute tic.
            if (ReadIndex != CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex])
            {
                CogPackerPriv_Pack(&CogPackerPriv.PackState[WheelIndex],
                                   (UINT32) CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][ReadIndex],
                                   COGONBUS_DATA_BITS_LEADING_COGS);

                PrevReadIndex = ReadIndex;
                ReadIndex     = (UINT8) CogPackerPriv_IncrementCircularBufferPointer((UINT16) ReadIndex, COGONBUS_BUFFER_LENGTH);

                // Pack the delta tic.
                if (ReadIndex != CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex])
                {
                    DeltaTic = (UINT16) (CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][ReadIndex]
                                         - CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][PrevReadIndex]);

                    CogPackerPriv_Pack(&CogPackerPriv.PackState[WheelIndex], (UINT32) DeltaTic, COGONBUS_DATA_BITS_LEADING_COGS);

                    PrevReadIndex = ReadIndex;
                    ReadIndex = (UINT8) CogPackerPriv_IncrementCircularBufferPointer((UINT16) ReadIndex, COGONBUS_BUFFER_LENGTH);

                    CogPackerPriv.LastDeltaTic[WheelIndex] = DeltaTic;

                    // Initialize packing compensation parameters.
                    CogPackerPriv.TicUnpacked[WheelIndex]      = CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][PrevReadIndex];
                    CogPackerPriv.DeltaTicUnpacked[WheelIndex] = DeltaTic;
                }
            }

            // Move the start pointer.
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = ReadIndex;
        }
    }
}

/**
 *  @brief Pack a part of the tic buffer.
 *
 *  Pack a part of the tic buffer.
 *
 *  @sut SUT_CogPackerPriv_PackTicsInPart()
 */
ND_STATIC void CogPackerPriv_PackTicsInPart(void)
{
    UINT8 WheelIndex;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        if (ND_BIT_LOW(CogPackerPriv.SensorError, WheelIndex))
        {
            CogPackerPriv_PackTicsInPartPerWheel(WheelIndex);
        }
    }
}

/**
 *  @brief Pack a part of the tic buffer for one wheel.
 *
 *  Pack a part of the tic buffer for one wheel.
 *
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPriv_PackTicsInPartPerWheel()
 */
ND_STATIC void CogPackerPriv_PackTicsInPartPerWheel(UINT8 WheelIndex)
{
    UINT8 TicsPacked = 0U;
    UINT8 MaxTicsToPack;

    if (CogPackerPriv.ExecutionSlot == (UINT8) COGPACKER_LAST_SLOT)
    {
        MaxTicsToPack = CogPackerPriv.TicsPerSlot[1U];
    }
    else
    {
        MaxTicsToPack = CogPackerPriv.TicsPerSlot[0U];
    }

    // Pack the remaining delta delta tics.
    if (CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] != CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex])
    {
        while ((CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] != CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex])
               && (TicsPacked < MaxTicsToPack))
        {
            INT16 DeltaDeltaTic = CogPackerPriv_GetDeltaDeltaTic(WheelIndex);

            if (CogPackerPriv.PackingShift != 0U)
            {
                // Compute the packed delta delta tic value.
                DeltaDeltaTic = (INT16) CogPackerPriv_I32RightShift((INT32) DeltaDeltaTic, CogPackerPriv.PackingShift);

                DeltaDeltaTic = CogPackerPriv_CompensateDeltaDeltaTic(DeltaDeltaTic, WheelIndex);
            }

            CogPackerPriv_PackDeltaDeltaTic(DeltaDeltaTic, WheelIndex);

            // Update the start pointer.
            CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex] = (UINT8) CogPackerPriv_IncrementCircularBufferPointer(
                (UINT16) CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex], COGONBUS_BUFFER_LENGTH);

            TicsPacked++;
        }
    }
}

/**
 *  @brief Get the delta delta tic corresponding to the tic currently pointed to by the StartPointer.
 *
 *  Get the delta delta tic corresponding to the tic currently pointed to by the StartPointer.
 *
 *  @note CogPackerPriv.LastDeltaTic[WheelIndex] must be set for this to return a correct value.
 *        CogPackerPriv.LastDeltaTic[WheelIndex] will be updated.
 *
 *  @return The DeltaDeltaTic value.
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPriv_GetDeltaDeltaTic()
 */
ND_STATIC INT16 CogPackerPriv_GetDeltaDeltaTic(UINT8 WheelIndex)
{
    INT16 DeltaDeltaTic;
    UINT16 DeltaTicTmp;
    UINT8 ReadIndex     = CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex];
    UINT8 PrevReadIndex = (UINT8) CogPackerPriv_DecrementCircularBufferPointer((UINT16) ReadIndex, (UINT16) COGONBUS_BUFFER_LENGTH);

    DeltaTicTmp = (UINT16) (CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][ReadIndex]
                            - CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][PrevReadIndex]);

    DeltaDeltaTic = CogPackerPriv_NormalizeDeltaDeltaTic((UINT16) (DeltaTicTmp - CogPackerPriv.LastDeltaTic[WheelIndex]));

    CogPackerPriv.LastDeltaTic[WheelIndex] = (UINT16) DeltaTicTmp;

    return DeltaDeltaTic;
}

/**
 *  @brief Packs a delta delta tic value to the output buffer.
 *
 *  Packs a delta delta tic value to the output buffer.
 *
 *  @note The CogPackerPriv.PackState:s must be initialized first.
 *
 *  @param[in] DeltaDeltaTic The DeltaDeltaTic value to be packed.
 *  @param[in] WheelIndex    Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPriv_PackDeltaDeltaTic()
 */
ND_STATIC void CogPackerPriv_PackDeltaDeltaTic(INT16 DeltaDeltaTic, UINT8 WheelIndex)
{
    UINT8 DeltaDeltaTicNegative;

    if (DeltaDeltaTic < 0)
    {
        DeltaDeltaTicNegative = 1U;
        DeltaDeltaTic         = -DeltaDeltaTic;
    }
    else
    {
        DeltaDeltaTicNegative = 0U;
    }

    CogPackerPriv_Pack(&CogPackerPriv.PackState[WheelIndex], DeltaDeltaTicNegative, 1U);
    CogPackerPriv_Pack(&CogPackerPriv.PackState[WheelIndex], (UINT32) DeltaDeltaTic, CogPackerPriv.PackingBits);
}

/**
 *  @brief Compensate the DeltaDeltaTic to remove drift due to rounding errors.
 *
 *  Compensate the DeltaDeltaTic to remove drift due to rounding errors.
 *
 *  @return The compensated DeltaDeltaTic value.
 *  @param[in] DeltaDeltaTic The DeltaDeltaTic value to be compensated to remove long-term cumulative rounding errors.
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPriv_CompensateDeltaDeltaTic()
 */
ND_STATIC INT16 CogPackerPriv_CompensateDeltaDeltaTic(INT16 DeltaDeltaTic, UINT8 WheelIndex)
{
    UINT16 PackingScaleHalf = ((UINT16) 1U) << (CogPackerPriv.PackingShift - 1U);
    INT16 DeltaDeltaTicUnpacked;
    UINT16 TicUnpackedTmp      = CogPackerPriv.TicUnpacked[WheelIndex];
    UINT16 DeltaTicUnpackedTmp = CogPackerPriv.DeltaTicUnpacked[WheelIndex];

    BOOL Compensate = ND_TRUE;

    // Compute the unpacked delta delta tic value.
    DeltaDeltaTicUnpacked = (INT16) CogPackerPriv_X86LeftShift((INT32) DeltaDeltaTic, CogPackerPriv.PackingShift);

    while (Compensate)
    {
        INT32 TicDiff;
        INT32 I32Tmp;
        UINT8 StartPointer = CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex];

        if (ABS_CHECK_LT(DeltaDeltaTic, (INT32) CogPackerPriv.MaxAbsDeltaDeltaTicPacked))
        {
            // Compute the difference between the unpacked.
            I32Tmp              = (((INT32) CogPackerPriv.DeltaTicUnpacked[WheelIndex]) + ((INT32) DeltaDeltaTicUnpacked));
            DeltaTicUnpackedTmp = (UINT16) I32Tmp;
            TicUnpackedTmp      = (UINT16) (CogPackerPriv.TicUnpacked[WheelIndex] + DeltaTicUnpackedTmp);

            TicDiff = CogPackerPriv_NormalizeDeltaDeltaTic(
                (UINT16) (CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][StartPointer] - TicUnpackedTmp));

            // Compensate the delta delta tic if needed.
            if (TicDiff > ((INT32) PackingScaleHalf))
            {
                DeltaDeltaTic++;
                DeltaDeltaTicUnpacked = (INT16) CogPackerPriv_X86LeftShift((INT32) DeltaDeltaTic, CogPackerPriv.PackingShift);
            }
            else
            {
                if (TicDiff < -((INT32) PackingScaleHalf))
                {
                    DeltaDeltaTic--;
                    DeltaDeltaTicUnpacked = (INT16) CogPackerPriv_X86LeftShift((INT32) DeltaDeltaTic, CogPackerPriv.PackingShift);
                }
                else
                {
                    Compensate = ND_FALSE;
                }
            }
        }
        else
        {
            Compensate          = ND_FALSE;
            I32Tmp              = (((INT32) CogPackerPriv.DeltaTicUnpacked[WheelIndex]) + ((INT32) DeltaDeltaTicUnpacked));
            DeltaTicUnpackedTmp = (UINT16) I32Tmp;
            TicUnpackedTmp      = CogPackerPriv.TicUnpacked[WheelIndex] + DeltaTicUnpackedTmp;
        }
    }

    // Update the delta tic and the sum.
    CogPackerPriv.DeltaTicUnpacked[WheelIndex] = DeltaTicUnpackedTmp;
    CogPackerPriv.TicUnpacked[WheelIndex]      = TicUnpackedTmp;

    return DeltaDeltaTic;
}

/**
 *  @brief Pack the header.
 *
 *  Pack the header.
 *
 *  @sut SUT_CogPackerPriv_PackHeader()
 */
ND_STATIC void CogPackerPriv_PackHeader(void)
{
    typeCogPackerPackState State;
    UINT8 WheelIndex;
    UINT8 HeaderErrorValue;
    UINT8 WriteBufferIndex;

    WriteBufferIndex = CogPackerPubl_GetWriteBufferIndex();

    CogPackerPriv_InitPackState(&State, CogPackerPriv.PackHeader[WriteBufferIndex]);

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        HeaderErrorValue = CogPackerPriv_GetHeaderErrorValue(WheelIndex);

        if (HeaderErrorValue == 0U)
        {
            CogPackerPriv_Pack(&State, CogPackerPriv.NoCogsNow[WheelIndex], COGONBUS_HEADER_BITS_NUMBER_OF_COGS);
        }
        else
        {
            CogPackerPriv_Pack(&State, HeaderErrorValue, COGONBUS_HEADER_BITS_NUMBER_OF_COGS);
        }
    }

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        // The packing shift is not yet calculated per wheel, but the
        // protocol allows for individual PackShift per wheel.
        CogPackerPriv_Pack(&State, CogPackerPriv.PackingShift, COGONBUS_HEADER_BITS_PACKING_SHIFT);
    }

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        // The packing bits is not yet calculated per wheel, but the
        // protocol allows for individual PackBits per wheel.
        CogPackerPriv_Pack(&State, CogPackerPriv.PackingBits, COGONBUS_HEADER_BITS_PACKING_BITS);
    }
}

/**
 *  @brief Get the error value for the NoOfCogs field in the message stream header, if appropriate.
 *
 *  Get the error value for the NoOfCogs field in the message stream header, if appropriate.
 *  If no error is set, return zero. If an error is set, return the error value for the wheel index.
 *  The error values have a priority ranking as follows:
 *      1. If CogPackerPriv.SensorError is set for that wheel, return COGONBUS_ERROR_VALUE_SENSOR
 *      2. If CogPackerPriv.BufferError is set for that wheel, return COGONBUS_ERROR_VALUE_BUFFER
 *
 *  @return    Return either zero in the case that neither SensorError or BufferError are set.
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPriv_GetHeaderErrorValue()
 */
ND_STATIC UINT8 CogPackerPriv_GetHeaderErrorValue(UINT8 WheelIndex)
{
    UINT8 ReturnValue = 0U;

    // Lowest priority error first, to be overwritten in case of higher priority errors.
    if (ND_BIT_HIGH(CogPackerPriv.BufferError, WheelIndex))
    {
        ReturnValue = COGONBUS_ERROR_VALUE_BUFFER;
    }
    if (ND_BIT_HIGH(CogPackerPriv.SensorError, WheelIndex))
    {
        ReturnValue = COGONBUS_ERROR_VALUE_SENSOR;
    }

    return ReturnValue;
}

/**
 *  @brief Calculates the packing shift.
 *
 *  Calculates the packing shift.
 *
 *  @return The packing shift.
 *  @param[in] MaxAbsDeltaDeltaTic The maximum value of a DeltaDeltaTic in the input buffer.
 *  @param[in] MaxAbsDeltaDeltaTicPacked The maximum value of a DeltaDeltaTic that can fit in the packed datastream.
 *
 *  @sut SUT_CogPackerPriv_CalcPackingShift()
 */
ND_STATIC UINT8 CogPackerPriv_CalcPackingShift(const UINT16 MaxAbsDeltaDeltaTic, const UINT16 MaxAbsDeltaDeltaTicPacked)
{
    UINT16 MaxAbsDeltaDeltaTicShifted;
    UINT8 PackingShift = 0U;

    // Compute the PackingShift factor.
    if (MaxAbsDeltaDeltaTicPacked == 0U)
    {
        PackingShift = (UINT8) COGONBUS_PACKING_MAX_SHIFT;
    }
    else
    {
        // Find the shift.
        MaxAbsDeltaDeltaTicShifted = MaxAbsDeltaDeltaTic;
        while ((MaxAbsDeltaDeltaTicShifted > MaxAbsDeltaDeltaTicPacked) && (PackingShift < ((UINT8) COGONBUS_PACKING_MAX_SHIFT)))
        {
            // Increase the shift.
            PackingShift++;

            // Compute the shifted absolute value (rounding).
            MaxAbsDeltaDeltaTicShifted = MaxAbsDeltaDeltaTic;
            MaxAbsDeltaDeltaTicShifted += ((UINT16) 1U << (PackingShift - 1U));
            MaxAbsDeltaDeltaTicShifted >>= PackingShift;

            // Check the shifted absolute value.
            if (MaxAbsDeltaDeltaTicShifted == 0U)
            {
                PackingShift = (UINT8) COGONBUS_PACKING_MAX_SHIFT;
            }
        }
    }

    return PackingShift;
}

/**
 *  @brief Calculate the max absolute value of the delta delta tics for all wheels.
 *
 *  Calculate the max absolute value of the delta delta tics for all wheels.
 *
 *  @return The max absolute value of the delta delta tics for all wheels.
 *
 *  @sut SUT_CogPackerPriv_GetMaxAbsDeltaDeltaTic()
 */
ND_STATIC UINT16 CogPackerPriv_GetMaxAbsDeltaDeltaTic(void)
{
    UINT16 U16Tmp;
    UINT16 MaxAbsDeltaDeltaTic;
    UINT8 WheelIndex;

    MaxAbsDeltaDeltaTic = 0U;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        if (ND_BIT_LOW(CogPackerPriv.SensorError, WheelIndex))
        {
            U16Tmp              = CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel(WheelIndex);
            MaxAbsDeltaDeltaTic = MAX(MaxAbsDeltaDeltaTic, U16Tmp);
        }
    }
    return MaxAbsDeltaDeltaTic;
}

/**
 *  @brief Calculate the max absolute value of the delta delta tics for one wheel.
 *
 *  Calculate the max absolute value of the delta delta tics for one wheel.
 *
 *  @return The max absolute value of the delta delta tics for WheelIndex.
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel()
 */
ND_STATIC UINT16 CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel(const UINT8 WheelIndex)
{
    UINT16 MaxAbsDeltaDeltaTic = 0U;

    // Make sure there are at least 3 time stamps in the buffer,
    // otherwise no delta delta tics needs to be packed.
    if (CogPackerPriv.NoCogsNow[WheelIndex] > 2U)
    {
        COG_TIC_TYPE TicTmp;
        UINT16 DeltaTic;
        INT16 DeltaDeltaTic;
        UINT8 ReadIndex;
        UINT8 PrevReadIndex;

        // Initialize indices.
        PrevReadIndex = CogPackerPriv.WheelCogBuffer.StartPointer[WheelIndex];
        ReadIndex     = (UINT8) CogPackerPriv_IncrementCircularBufferPointer(PrevReadIndex, COGONBUS_BUFFER_LENGTH);

        // Compute the delta tic.
        TicTmp   = (UINT16) (CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][ReadIndex]
                           - CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][PrevReadIndex]);
        DeltaTic = (UINT16) TicTmp;

        // Update the indices.
        PrevReadIndex = ReadIndex;
        ReadIndex     = (UINT8) CogPackerPriv_IncrementCircularBufferPointer(PrevReadIndex, COGONBUS_BUFFER_LENGTH);

        // Compute the max absolute value of the DeltaDeltaTics.
        while (ReadIndex != CogPackerPriv.WheelCogBuffer.EndPointer[WheelIndex])
        {
            // Compute the delta delta tic.
            TicTmp        = (UINT16) (CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][ReadIndex]
                               - CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex][PrevReadIndex]);
            DeltaDeltaTic = CogPackerPriv_NormalizeDeltaDeltaTic((UINT16) (TicTmp - DeltaTic));
            DeltaTic      = (UINT16) TicTmp;

            // Compute the absolute value of the delta delta tic.
            if (DeltaDeltaTic < 0)
            {
                DeltaDeltaTic = -DeltaDeltaTic;
            }

            // Update the the max value.
            if (MaxAbsDeltaDeltaTic < ((UINT16) DeltaDeltaTic))
            {
                MaxAbsDeltaDeltaTic = (UINT16) DeltaDeltaTic;
            }

            // Update the indices.
            PrevReadIndex = ReadIndex;
            ReadIndex     = (UINT8) CogPackerPriv_IncrementCircularBufferPointer(PrevReadIndex, COGONBUS_BUFFER_LENGTH);
        }
    }

    return MaxAbsDeltaDeltaTic;
}

/**
 *  @brief Calculate the max absolute value of the packed delta delta tics.
 *
 *  Calculate the max absolute value of the packed delta delta tics.
 *  This function also updates the number of packing bits.
 *
 *  @return The max absolute value of the packed delta delta tics.
 *  @param[in]  TotalNoOfLeadingCogs The total number of leading tics.
 *  @param[in]  NumberOfCogsPacked   The number of packed tics.
 *
 *  @sut SUT_CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked()
 */
ND_STATIC UINT16 CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(const UINT8 TotalNoOfLeadingCogs, const UINT16 NumberOfCogsPacked)
{
    UINT16 MaxAbsDeltaDeltaTicPacked;
    UINT16 CogDataStreamSizeBits = (UINT16) (COGONBUS_DATA_SIZE * 8);
    UINT16 MaxBits;
    UINT16 MaxAbsBits;
    UINT8 MaxAbsBitsData;

    // Compute the maximum allowed bits allowed per delta delta tic by
    // removing the leading tics (two bytes each) and then dividing with
    // the number of tics to be packed.
    MaxBits = CogDataStreamSizeBits;
    MaxBits -= ((UINT16) TotalNoOfLeadingCogs) * COGONBUS_DATA_BITS_LEADING_COGS;
    MaxBits /= NumberOfCogsPacked;

    // Reserve one bit for the sign of the delta delta tic values.
    MaxAbsBits = MaxBits;
    // LCOV_EXCL_START
    if (MaxAbsBits > 0U)
    {
        // Note: This if case is hard to trigger. One needs to drive so fast that the buffer fills up
        // and have a very small COGONBUS_DATA_SIZE. Kept for safety but excluded from code coverage.
        MaxAbsBits--;
    }
    // LCOV_EXCL_STOP

    // Limit the number of bits. There are only 4 bits to describe this
    // in the header.
    MaxAbsBits = MIN(MaxAbsBits, COGONBUS_PACKING_MAX_SHIFT);

    // Compute the packing bits.
    CogPackerPriv.PackingBits = (UINT8) MaxAbsBits;
    MaxAbsBitsData            = CogPackerPriv_GetBits((INT32) CogPackerPriv.MaxAbsDeltaDeltaTic);
    if (CogPackerPriv.PackingBits > MaxAbsBitsData)
    {
        CogPackerPriv.PackingBits = MaxAbsBitsData;
    }

    // Compute the maximum allowed absolute value of the packed delta
    // delta tic.
    MaxAbsDeltaDeltaTicPacked = ((UINT16) 1U << MaxAbsBits) - 1U;

    return MaxAbsDeltaDeltaTicPacked;
}

/**
 *  @brief Compute deltadeltatic modulo overflow with sign for closest
 *  direction.
 *
 *  Compute deltadeltatic modulo overflow with sign for closest direction. Can
 *  handle uint32 overflows.
 *
 *  @return DeltaTic % CarTimerOverflow.
 *  @param[in] DeltaDeltaTic The in delta tic.
 *
 *  @sut SUT_CogPackerPriv_NormalizeDeltaDeltaTic()
 */
ND_STATIC INT16 CogPackerPriv_NormalizeDeltaDeltaTic(const UINT16 DeltaDeltaTic)
{
    UINT16 DeltaDeltaTicTmp = DeltaDeltaTic;

    if ((UINT32) DeltaDeltaTicTmp >= (((UINT32) COGPACKER_OUTPUT_TIMER_OVERFLOW) >> 1U))
    {
        DeltaDeltaTicTmp -= ((UINT16) COGPACKER_OUTPUT_TIMER_OVERFLOW);
    }

    return ((INT16) DeltaDeltaTicTmp);
}

/**
 *  @brief Check if buffer could be flooded next time we call CogPackerPriv_ProcessCogsFromRte
 *
 *  Check if buffer could be flooded next time we call CogPackerPriv_ProcessCogsFromRte
 *
 *  @return True if buffer can't hold ND_MAX_NOC without being flooded, otherwise False.
 *
 *  @sut SUT_CogPackerPriv_BufferFlooded()
 */
ND_STATIC BOOL CogPackerPriv_BufferFlooded(void)
{
    UINT8 WheelIndex;
    BOOL retVal = ND_FALSE;

    for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
    {
        if ((UINT8) (COGONBUS_BUFFER_LENGTH - CogPackerPriv.NoCogsNow[WheelIndex]) < (UINT8) ND_MAX_NOC)
        {
            retVal = ND_TRUE;
        }
    }

    return retVal;
}

/**
 *  @brief Initialize the CogPacker.
 *
 *  Initializes CogPacker and returns the status.
 *
 *  @sut SUT_CogPackerPubl_Initialize()
 */
void CogPackerPubl_Initialize(void)
{
    // Reset all structs.
    (void) memset(&CogPackerPriv, 0, sizeof(typeCogPackerPriv));
    (void) memset(&CogPackerPubl, 0, sizeof(typeCogPackerPubl));

    CogPackerPriv.BufferError     = 0U;
    CogPackerPriv.ExecutionSlot   = (UINT8) COGPACKER_LAST_SLOT;
    CogPackerPriv.SensorError     = 0U;
    CogPackerPriv.SequenceCounter = COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE;
}

/**
 *  @brief Execute the CogPacker.
 *
 *  Executes one step of the CogPacker.
 *
 *  @suit SUIT_CogPackerPubl_Execute()
 */
void CogPackerPubl_Execute(void)
{
    UINT8 WheelIndex;

    CogPackerPriv.ExecutionSlot++;
    if (CogPackerPriv.ExecutionSlot == (UINT8) COGPACKER_NUMBER_OF_SLOTS)
    {
        CogPackerPriv.ExecutionSlot = 0U;
    }

    // 1. Read RTE interface with WSS tics every 20ms.
    if ((CogPackerPriv.ExecutionSlot % (UINT8) COGONBUS_MSGS_PER_CYCLE) == 0U)
    {
        CogPackerPriv_ProcessCogsFromRte();
    }

    // 2. Run Pack function when 100ms data is received.
    // Packed data is put in Output buffer.
    if (CogPackerPriv.ExecutionSlot == (UINT8) COGPACKER_LAST_SLOT)
    {
        CogPackerPriv_LockCounters();

        CogPackerPriv_LockErrors();

        CogPackerPriv_CalculatePackingParameters();

        CogPackerPriv_InitPackStates();

        CogPackerPriv_PackLeadingTics();

        // Protection against flooded buffer.
        // If flooded, set amount of ticks to pack to ND_MAX_NOC in order to free ND_MAX_NOC slots in buffer.
        if (CogPackerPriv_BufferFlooded())
        {
            CogPackerPriv.TicsPerSlot[1U] = ND_MAX_NOC;
        }
    }

    CogPackerPriv_PackTicsInPart();

    if (CogPackerPriv.ExecutionSlot == (UINT8) COGPACKER_SECOND_TO_LAST_SLOT)
    {
        // Pack the header.
        CogPackerPriv_PackHeader();

        CogPackerPriv_SwitchBuffers();

        CogPackerPriv.SequenceCounter = 0U;


        // End stage
        for (WheelIndex = 0U; WheelIndex < ND_WHEEL_COUNT; WheelIndex++)
        {
            // In case not all cogs where processed in cycle we skip to end.
            CogPackerPriv_MoveCogBufferPointer(WheelIndex);
        }
    }
}

/**
 *  @brief Get the current execution slot.
 *
 *  Get the current execution slot.
 *
 *  @return The current execution slot.
 *
 *  @sut SUT_CogPackerPubl_GetExecutionSlot()
 */
UINT8 CogPackerPubl_GetExecutionSlot(void)
{
    return CogPackerPriv.ExecutionSlot;
}

/**
 *  @brief Get the cog buffer.
 *
 *  Get the cog buffer.
 *
 *  @return The cog buffer.
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPubl_GetWheelCogBuffer()
 */
UINT8* CogPackerPubl_GetWheelCogBuffer(const UINT8 WheelIndex)
{
    return (UINT8*) CogPackerPriv.WheelCogBuffer.Buffer[WheelIndex];
}

/**
 *  @brief Get the number of cogs in buffer.
 *
 *  Get the number of cogs in buffer.
 *
 *  @return The number of cogs.
 *  @param[in] WheelIndex Zero-based wheel index: 0=FL, 1=FR, 2=RL, 3=RR.
 *
 *  @sut SUT_CogPackerPubl_GetWheelCogBufferCounter()
 */
UINT8 CogPackerPubl_GetWheelCogBufferCounter(const UINT8 WheelIndex)
{
    return CogPackerPriv.WheelCogBuffer.Counter[WheelIndex];
}

/**
 *  @brief Get the sequence counter.
 *
 *  Get the sequence counter.
 *
 *  @return The sequence counter.
 *
 *  @sut SUT_CogPackerPubl_GetSequenceCounter()
 */
UINT8 CogPackerPubl_GetSequenceCounter(void)
{
    return CogPackerPriv.SequenceCounter;
}

/**
 *  @brief Get the sensor error flag.
 *
 *  Get the sensor error flag.
 *
 *  @return The sensor error flag.
 *
 *  @sut SUT_CogPackerPubl_GetSensorError()
 */
UINT8 CogPackerPubl_GetSensorError(void)
{
    return CogPackerPriv.SensorError;
}

/**
 *  @brief Get the buffer error flag.
 *
 *  Get the buffer error flag.
 *
 *  @return The buffer error flag.
 *
 *  @sut SUT_CogPackerPubl_GetBufferError()
 */
UINT8 CogPackerPubl_GetBufferError(void)
{
    return CogPackerPriv.BufferError;
}

/**
 *  @brief Get the packing shift.
 *
 *  Get the packing shift.
 *
 *  @return The packing shift.
 *
 *  @sut SUT_CogPackerPubl_GetPackingShift()
 */
UINT8 CogPackerPubl_GetPackingShift(void)
{
    return CogPackerPriv.PackingShift;
}


/**
 *  @brief Get the next WSS message.
 *
 *  Function called from integration layer to get next packed wss data message.
 *
 *  This is the function called from integration layer each time a
 *  server call has been made to get packed data and send on vehicle
 *  bus. Note that the CONFIG_COGONBUS_MSG_SIZE bytes is just a data chunk read from the
 *  Output buffer, i e does not need to begin with a frame header. The
 *  message however starts with a 1 byte data header.
 *
 *  The data header consists of sensor error flag (1 bit), internal cog
 *  packer error flag (1 bit), and a sequence counter (6 bits).
 *
 *  The error flags are reset once the last message in the buffer is
 *  read. The sequence counter size was chosen for CAN compatibility, as
 *  60 messages will be needed.
 *
 *  @sut SUT_CogPackerPubl_GetWssMsg()
 */
void CogPackerPubl_GetWssMsg(void)
{
    UINT16 ReadIndex;
    UINT8 ReadBufferIndex = CogPackerPubl_GetReadBufferIndex();
    UINT8 WriteIndex;

    (void) memset(CogPackerPubl.BusMessage, 0, CONFIG_COGONBUS_MSG_SIZE);

    // First pack the sequence counter
    CogPackerPubl.BusMessage[0U] = CogPackerPriv_CreateDataHeader();

    if (CogPackerPriv.SequenceCounter != ((UINT8) COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE))
    {
        if (CogPackerPriv.SequenceCounter == 0U)
        {
            // Pack the 8 byte header, then 15 bytes of packed tic data.
            ReadIndex = 0U;
            for (WriteIndex = 1U; WriteIndex < ((UINT8) COGONBUS_HEADER_SIZE + 1U); WriteIndex++)
            {
                CogPackerPubl.BusMessage[WriteIndex] = CogPackerPriv.PackHeader[ReadBufferIndex][ReadIndex];
                ReadIndex++;
            }

            ReadIndex = 0U;
            for (WriteIndex = ((UINT8) COGONBUS_HEADER_SIZE) + ((UINT8) 1U); WriteIndex < ((UINT8) CONFIG_COGONBUS_MSG_SIZE);
                 WriteIndex++)
            {
                CogPackerPubl.BusMessage[WriteIndex] = CogPackerPriv.PackedData[ReadBufferIndex][ReadIndex];
                ReadIndex++;
            }
        }
        else
        {
            UINT8 Offset;

            // Pack 23 bytes of packed tic data.
            Offset = (UINT8) CONFIG_COGONBUS_MSG_SIZE;
            Offset -= ((UINT8) COGONBUS_HEADER_SIZE);
            Offset -= ((UINT8) 1U);

            ReadIndex = ((UINT16) CONFIG_COGONBUS_MSG_SIZE) - ((UINT16) 1U);
            ReadIndex *= (((UINT16) CogPackerPriv.SequenceCounter) - 1U);
            ReadIndex += Offset;

            for (WriteIndex = 1U; WriteIndex < ((UINT8) CONFIG_COGONBUS_MSG_SIZE); WriteIndex++)
            {
                CogPackerPubl.BusMessage[WriteIndex] = CogPackerPriv.PackedData[ReadBufferIndex][ReadIndex];
                ReadIndex++;
            }
        }

        CogPackerPriv.SequenceCounter++;
        if (CogPackerPriv.SequenceCounter == ((UINT8) COGONBUS_MSGS_PER_100_MS))
        {
            CogPackerPriv.SequenceCounter = 0U;
        }
    }
}


/**  @} */
