/***************************************************************************/
/*  Source document                                                        */
/***************************************************************************/
/*                                                                         */
/*  Author:              NIRA Dynamics AB, copyright 2020-2026.            */
/*                       All rights reserved.                              */
/*                                                                         */
/*  Description:                                                           */
/*   CogPacker XCP service, source code.                                   */
/***************************************************************************/
/** @addtogroup CogPackerSwc
 *  @{
 *  @file CogPackerSwcXcp_auto.c
 *  @brief This file contains the source code of CogPackerSwcXcp.
 */

/* Include definition files. */
#include "CogPackerMacros.h"
#include <string.h>
#include "CogPacker.h"
#include "CogPackerSwc.h"
#include "CogPackerSwcXcp.h"
#include "CogPackerSwcXcpPriv.h"
#include "CogPackerSwcXcpVars_auto.h"


/**
 *  @public
 *  @brief Update the XCP variables.
 *
 *  Update the XCP variables.
 *
 *  @scit SCIT_CogPackerSwcXcp_UpdateXcpVariables()
 *  @scit SCIT_CogPackerSwcXcp_IgnitionOn()
 */
void CogPackerSwcXcp_UpdateXcpVariables(void)
{
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFL)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->St),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFL,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->St);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFR)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->St),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFR,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->St);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRL)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->St),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRL,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->St);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRR)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->St),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRR,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->St);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_TimeStampCountFL)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->NrOfEdge),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_TimeStampCountFL,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->NrOfEdge);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_TimeStampCountFR)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->NrOfEdge),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_TimeStampCountFR,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->NrOfEdge);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_TimeStampCountRL)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->NrOfEdge),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_TimeStampCountRL,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->NrOfEdge);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_TimeStampCountRR)
                         == sizeof(Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->NrOfEdge),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_TimeStampCountRR,
                          Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->NrOfEdge);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFL)
                         == sizeof(CogPackerPubl_GetWheelCogBufferCounter(ND_FL)),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFL, CogPackerPubl_GetWheelCogBufferCounter(ND_FL));
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFR)
                         == sizeof(CogPackerPubl_GetWheelCogBufferCounter(ND_FR)),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFR, CogPackerPubl_GetWheelCogBufferCounter(ND_FR));
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRL)
                         == sizeof(CogPackerPubl_GetWheelCogBufferCounter(ND_RL)),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRL, CogPackerPubl_GetWheelCogBufferCounter(ND_RL));
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRR)
                         == sizeof(CogPackerPubl_GetWheelCogBufferCounter(ND_RR)),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRR, CogPackerPubl_GetWheelCogBufferCounter(ND_RR));
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_PackerState) == sizeof(CogPackerSwc_GetMainStatePacker()), _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_PackerState, CogPackerSwc_GetMainStatePacker());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_ExecutionSlot) == sizeof(CogPackerPubl_GetExecutionSlot()), _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_ExecutionSlot, CogPackerPubl_GetExecutionSlot());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_SensorError) == sizeof(CogPackerPubl_GetSensorError()), _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_SensorError, CogPackerPubl_GetSensorError());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_BufferError) == sizeof(CogPackerPubl_GetBufferError()), _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_BufferError, CogPackerPubl_GetBufferError());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_PackingShift) == sizeof(CogPackerPubl_GetPackingShift()), _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_PackingShift, CogPackerPubl_GetPackingShift());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_WriteBufferIndex) == sizeof(CogPackerPubl_GetWriteBufferIndex()),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_WriteBufferIndex, CogPackerPubl_GetWriteBufferIndex());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_ReadBufferIndex) == sizeof(CogPackerPubl_GetReadBufferIndex()),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_ReadBufferIndex, CogPackerPubl_GetReadBufferIndex());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_SenderState) == sizeof(CogPackerSwc_GetMainStateSender()), _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_SenderState, CogPackerSwc_GetMainStateSender());

    CogPackerSwcXcpVars.CPXcp_IgnitionOn = Rte_IRead_CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv() == NDSWC_FLAG_YES;

    CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFL = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->St;

    CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFR = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->St;

    CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRL = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->St;

    CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRR = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->St;

    CogPackerSwcXcpVars.CPXcp_TimeStampCountFL = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->NrOfEdge;

    CogPackerSwcXcpVars.CPXcp_TimeStampCountFR = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->NrOfEdge;

    CogPackerSwcXcpVars.CPXcp_TimeStampCountRL = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->NrOfEdge;

    CogPackerSwcXcpVars.CPXcp_TimeStampCountRR = Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->NrOfEdge;

    CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFL = CogPackerPubl_GetWheelCogBufferCounter(ND_FL);

    CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFR = CogPackerPubl_GetWheelCogBufferCounter(ND_FR);

    CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRL = CogPackerPubl_GetWheelCogBufferCounter(ND_RL);

    CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRR = CogPackerPubl_GetWheelCogBufferCounter(ND_RR);

    CogPackerSwcXcpVars.CPXcp_PackerState = CogPackerSwc_GetMainStatePacker();

    CogPackerSwcXcpVars.CPXcp_ExecutionSlot = CogPackerPubl_GetExecutionSlot();

    CogPackerSwcXcpVars.CPXcp_SensorError = CogPackerPubl_GetSensorError();

    CogPackerSwcXcpVars.CPXcp_BufferError = CogPackerPubl_GetBufferError();

    CogPackerSwcXcpVars.CPXcp_PackingShift = CogPackerPubl_GetPackingShift();

    CogPackerSwcXcpVars.CPXcp_WriteBufferIndex = CogPackerPubl_GetWriteBufferIndex();

    CogPackerSwcXcpVars.CPXcp_ReadBufferIndex = CogPackerPubl_GetReadBufferIndex();

    CogPackerSwcXcpVars.CPXcp_SenderState = CogPackerSwc_GetMainStateSender();








}

/**
 *  @public
 *  @brief Update the 10ms WSS sender XCP variables.
 *
 *  Update the WSS sender XCP variables which are changed at
 *  10ms rate, i e faster than the 20ms CogPacker XCP variables.
 *
 *  @scit SCIT_CogPackerSwcXcp_Update10msXcpVariables()
 */
void CogPackerSwcXcp_Update10msXcpVariables(void)
{
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_MemoryInitialized) == sizeof(CogPackerSwc_IsMemoryInitialized()),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_MemoryInitialized, CogPackerSwc_IsMemoryInitialized());

    CogPackerSwcXcpVars.CPXcp_MemoryInitialized = CogPackerSwc_IsMemoryInitialized();
}

/**
 *  @public
 *  @brief Update the 5ms WSS sender XCP variables.
 *
 *  Update the WSS sender XCP variables which are changed at
 *  5ms rate, i e faster than the 20ms CogPacker XCP variables.
 *
 *  @scit SCIT_CogPackerSwcXcp_Update5msXcpVariables()
 */
void CogPackerSwcXcp_Update5msXcpVariables(void)
{
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_SenderSequenceCounter) == sizeof(CogPackerPubl_GetSequenceCounter()),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_SenderSequenceCounter, CogPackerPubl_GetSequenceCounter());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_SenderRTESendError) == sizeof(CogPackerSwc_GetRTESendError()),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_SenderRTESendError, CogPackerSwc_GetRTESendError());
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_SenderBusMessageHeader) == sizeof(CogPackerPubl.BusMessage[0]),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_SenderBusMessageHeader, CogPackerPubl.BusMessage[0]);
    ND_STATIC_ASSERT((sizeof(CogPackerSwcXcpVars.CPXcp_SenderBusMessage) / sizeof(CogPackerSwcXcpVars.CPXcp_SenderBusMessage[0]))
                         == (UINT32) CONFIG_COGONBUS_MSG_SIZE,
                     _XCP_LENGTH);
    ND_STATIC_ASSERT(sizeof(CogPackerSwcXcpVars.CPXcp_SenderBusMessage[0]) == sizeof((CogPackerPubl.BusMessage)[0]),
                     _XCP_COPY_SIZE);
    ND_STATIC_ASSERT_TYPE(CogPackerSwcXcpVars.CPXcp_SenderBusMessage[0], (CogPackerPubl.BusMessage)[0]);
    ND_STATIC_ASSERT_ARRAY_CAPACITY(CogPackerPubl.BusMessage, CPXCP_SENDER_BUS_MESSAGE_SIZE);

    CogPackerSwcXcpVars.CPXcp_SenderSequenceCounter = CogPackerPubl_GetSequenceCounter();

    CogPackerSwcXcpVars.CPXcp_SenderRTESendError = CogPackerSwc_GetRTESendError();

    CogPackerSwcXcpVars.CPXcp_SenderBusMessageHeader = CogPackerPubl.BusMessage[0];

    {
        const uint8* input = CogPackerPubl.BusMessage;
        uint32 index;
        for (index = 0U; index < (uint32) CPXCP_SENDER_BUS_MESSAGE_SIZE; ++index)
        {
            CogPackerSwcXcpVars.CPXcp_SenderBusMessage[index] = (uint8) input[index];
        }
    }
}

/** @}  */
