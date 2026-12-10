/**
 * @addtogroup CogPacker
 * @{
 * @file CogPackerPriv.h
 * @brief This file contains the private definitions of CogPacker.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

// Declare the module as defined.
#if !defined(COGPACKERPRIV_H)
#define COGPACKERPRIV_H

#include "CogOnBusDefines.h"
#include "CogPackerDefines.h"
#include "CogPackerConfigTranslator_auto.h"

#if (COGPACKER_INPUT_TIMER_RESOLUTION == 100)
#define COGPACKER_PRIV_CONVERT_COG(x) ((COG_TIC_TYPE) ((x + 2U) >> 2U))
#else
#define COGPACKER_PRIV_CONVERT_COG(x) ((COG_TIC_TYPE) (x))
#endif

/** @brief Struct defining the pack state. */
typedef struct
{
    /** @brief Pointer to the data. */
    UINT8* Ptr;
    /** @brief Current position in the data. */
    UINT16 Pos;
    /** @brief Bit position in data. */
    UINT8 BitPos;
} typeCogPackerPackState;

/**
 *  @struct typeWheelCogBuffer
 *  @brief  Structure for buffering cog data between executions of COG.
 *
 *  Structure for buffering cog data between executions of COG.
 */
typedef struct
{
    /**  @brief Actual cog buffer.
     *
     *  In CogPacker we use the TIC type because we want to store the
     *  cogs in the same variable type used in the RTE interface since
     *  we do not scale the cogs until we run the packing algorithms.
     */
    COG_TIC_TYPE Buffer[ND_WHEEL_COUNT][COGONBUS_BUFFER_LENGTH];

    /**  @brief The pointer to next empty tic slot in buffer.
     *
     *  The pointer to next empty tic slot in buffer.
     */
    UINT8 Counter[ND_WHEEL_COUNT];

    /**  @brief The pointer to the first tic in the buffer.
     *
     *  The pointer to the first tic in the buffer.
     */
    UINT8 StartPointer[ND_WHEEL_COUNT];

    /**  @brief The pointer to the slot after the last tic in the buffer.
     *
     *  The pointer to the slot after the last tic in the buffer,
     *  at the time when the pointers are locked.
     */
    UINT8 EndPointer[ND_WHEEL_COUNT];

    /**  @brief Flag (bitfield) for sensor error.
     *
     *  Flag (bitfield) for sensor error.
     */
    UINT8 SensorError;

    /**  @brief Flag (bitfield) for buffer error.
     *
     *  Flag (bitfield) for buffer error.
     */
    UINT8 BufferError;

} typeWheelCogPackerBuffer;

/**
 *  @struct typeCogPackerPriv
 *  @brief  Definition of the private data structure of the CogPacker module.
 *
 *  Definition of the private data structure of the CogPacker module.
 */
typedef struct
{
    /**  @brief Buffer for storing cog data between executions.
     *
     *  Buffer for storing cog data between executions.
     */
    typeWheelCogPackerBuffer WheelCogBuffer;

    /**  @brief The pack states for packing each wheels data.
     *
     *  The pack states for packing each wheels data.
     */
    typeCogPackerPackState PackState[ND_WHEEL_COUNT];

    /**  @brief The max allowed absolute value of the packed delta delta tics.
     *
     *  The max allowed absolute value of the packed delta delta tics.
     */
    UINT16 MaxAbsDeltaDeltaTicPacked;

    /**  @brief The max absolute value of the delta delta tics.
     *
     *  The max absolute value of the delta delta tics.
     */
    UINT16 MaxAbsDeltaDeltaTic;

    /**  @brief The number of packed tics.
     *
     *  The number of packed tics.
     */
    UINT16 NumberOfCogsPacked;

    /**  @brief The last calculated DeltaTic for a wheel.
     *
     *  The last calculated DeltaTic for a wheel.
     */
    UINT16 LastDeltaTic[ND_WHEEL_COUNT];

    /**  @brief The value of the absolute tic if the so far packed data is unpacked.
     *
     *  The value of the absolute tic if the so far packed data is unpacked.
     *
     *  When packing DeltaDeltaTics lossy, some rounding errors can occur. If lossy packing is used, when a DeltaDeltaTic is
     *  packed this value is also updated with the value of the unpacked data stream. If this value drifts too far from the
     *  value in the input buffer the DeltaDeltaTic will be compensated to close the gap.
     */
    UINT16 TicUnpacked[ND_WHEEL_COUNT];

    /**  @brief The value of the delta tic if the so far packed data is unpacked.
     *
     *  The value of the delta tic if the so far packed data is unpacked.
     *
     *  @see TicUnpacked
     */
    UINT16 DeltaTicUnpacked[ND_WHEEL_COUNT];


    /**  @brief The header buffer.
     *
     *  The header buffer.
     */
    UINT8 PackHeader[2][COGONBUS_HEADER_SIZE];

    /**  @brief The data buffer.
     *
     *  The data buffer.
     */
    UINT8 PackedData[2][COGONBUS_DATA_SIZE];

    /**  @brief The buffer index.
     *
     *  The buffer index.
     */
    UINT8 BufferIndex;

    /**  @brief The number of tics in the buffer.
     *
     *  The number of tics in the buffer.
     */
    UINT8 NoCogsNow[ND_WHEEL_COUNT];

    /**  @brief The total number of leading tics.
     *
     *  The total number of leading tics.
     */
    UINT8 TotalNoOfLeadingCogs;

    /**  @brief The packing shift factor.
     *
     *  The packing shift factor.
     */
    UINT8 PackingShift;

    /**  @brief The number of packing bits per delta delta tic.
     *
     *  The number of packing bits per delta delta tic.
     */
    UINT8 PackingBits;

    /**  @brief The maximum number of tics allowed to be packed in a execution slot.
     *
     *  The maximum number of tics allowed to be packed in a execution slot. Used for balancing CPU load.
     *
     * TicsPerSlot[0] is for slot 0..N-1
     * TicsPerSlot[1] is for slot N
     */
    UINT8 TicsPerSlot[2U];

    /**  @brief The execution slot.
     *
     *  The execution slot.
     */
    UINT8 ExecutionSlot;

    /**  @brief The sequence counter.
     *
     *  The sequence counter: [0, COGONBUS_MSGS_PER_100_MS - 1]
     */
    UINT8 SequenceCounter;

    /**  @brief Flag for sensor error.
     *
     *  Flag for sensor error.
     */
    UINT8 SensorError;

    /**  @brief Flag for buffer overflow error.
     *
     *  Flag for buffer overflow error.
     */
    UINT8 BufferError;
} typeCogPackerPriv;


/**
 * @name Private functions
 * @{
 */
ND_STATIC void CogPackerPriv_InitPackState(typeCogPackerPackState* State, UINT8* BlockPtr);
ND_STATIC void CogPackerPriv_InitPackStateWithOffset(typeCogPackerPackState* State, UINT8* BlockPtr, UINT16 Bits);
ND_STATIC void CogPackerPriv_Pack(typeCogPackerPackState* State, const UINT32 InValue, const UINT8 InBits);
ND_STATIC UINT8 CogPackerPriv_DownShift16(UINT32* X);
ND_STATIC UINT8 CogPackerPriv_UpShiftMax16(UINT16* X);
ND_STATIC UINT8 CogPackerPriv_GetBits(const INT32 X);
ND_STATIC UINT16 CogPackerPriv_IncrementCircularBufferPointer(UINT16 PointerValue, UINT16 BufferSize);
ND_STATIC UINT16 CogPackerPriv_DecrementCircularBufferPointer(UINT16 PointerValue, UINT16 BufferSize);
ND_STATIC INT32 CogPackerPriv_I32RightShift(const INT32 Value, const UINT8 ShiftFactor);
ND_STATIC INT32 CogPackerPriv_X86LeftShift(const INT32 Value, const UINT8 ShiftFactor);

ND_STATIC UINT8 CogPackerPriv_CalcPackingShift(const UINT16 MaxAbsDeltaDeltaTic, const UINT16 MaxAbsDeltaDeltaTicPacked);

ND_STATIC UINT16 CogPackerPriv_GetMaxAbsDeltaDeltaTic(void);
ND_STATIC UINT16 CogPackerPriv_GetMaxAbsDeltaDeltaTicPerWheel(const UINT8 WheelIndex);
ND_STATIC UINT16 CogPackerPriv_CalcMaxAbsDeltaDeltaTicPacked(const UINT8 TotalNoOfLeadingCogs, const UINT16 NumberOfCogsPacked);

ND_STATIC INT16 CogPackerPriv_NormalizeDeltaDeltaTic(const UINT16 DeltaDeltaTic);
ND_STATIC BOOL CogPackerPriv_BufferFlooded(void);

ND_STATIC void CogPackerPriv_LockCounters(void);
ND_STATIC void CogPackerPriv_LockErrors(void);
ND_STATIC void CogPackerPriv_MoveCogBufferPointer(const UINT8 WheelIndex);

ND_STATIC void CogPackerPriv_SwitchBuffers(void);

ND_STATIC void CogPackerPriv_CalculatePackingParameters(void);
ND_STATIC void CogPackerPriv_CalculateTicsPerSlot(void);
ND_STATIC void CogPackerPriv_InitPackStates(void);
ND_STATIC void CogPackerPriv_PackLeadingTics(void);
ND_STATIC void CogPackerPriv_PackTicsInPart(void);
ND_STATIC void CogPackerPriv_PackTicsInPartPerWheel(UINT8 WheelIndex);
ND_STATIC INT16 CogPackerPriv_GetDeltaDeltaTic(UINT8 WheelIndex);
ND_STATIC void CogPackerPriv_PackDeltaDeltaTic(INT16 DeltaDeltaTic, UINT8 WheelIndex);
ND_STATIC INT16 CogPackerPriv_CompensateDeltaDeltaTic(INT16 DeltaDeltaTic, UINT8 WheelIndex);
ND_STATIC void CogPackerPriv_PackHeader(void);
ND_STATIC UINT8 CogPackerPriv_GetHeaderErrorValue(UINT8 WheelIndex);

ND_STATIC void CogPackerPriv_ProcessCogsFromRte(void);
ND_STATIC UINT8 CogPackerPriv_CreateDataHeader(void);

ND_STATIC
void CogPackerPriv_RegisterCog(const UINT8 WheelIndex, const COG_TIC_TYPE TicData);

/**  @} */
#endif // COGPACKERPRIV_H

/**  @} */
