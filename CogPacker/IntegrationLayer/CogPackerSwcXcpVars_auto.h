/*****************************************************************************/
/*  Header document                                                          */
/*****************************************************************************/
/*                                                                           */
/*  Author:              NIRA Dynamics AB, copyright 2020-2026.              */
/*                       All rights reserved.                                */
/*                                                                           */
/*  Description:                                                             */
/*   CogPacker XCP storage declarations and measurement metadata.             */
/*****************************************************************************/
/** @addtogroup CogPackerSwc
 *  @{
 *  @file CogPackerSwcXcpVars_auto.h
 *  @brief This file contains the declaration of the CogPackerSwcXcpVars struct.
 */

#if !defined(COGPACKER_SWC_XCP_VARS_AUTO_H)
/* Declare the module as defined. */
#define COGPACKER_SWC_XCP_VARS_AUTO_H

/* Include definition files. */
/******************************************************
IMPORTANT: This file may be sent to customer as part
           of the delivery package.

           Only Platform_Types.h may remain included
           after delivery processing.
           Some compilers may include struct definitions
           for any struct in the included files.
******************************************************/
#include "Platform_Types.h"

/* XCP array capacities begin. */

/** Number of elements in the CPXcp_SenderBusMessage XCP buffer. */
#define CPXCP_SENDER_BUS_MESSAGE_SIZE 48U

/* XCP array capacities end. */

/** Definitions of the XCP variables. */
typedef struct
{
    /** IgnitionOn. */
    boolean CPXcp_IgnitionOn;
    /** WheelSpeedInvalidFL. */
    uint8 CPXcp_WheelSpeedInvalidFL;
    /** WheelSpeedInvalidFR. */
    uint8 CPXcp_WheelSpeedInvalidFR;
    /** WheelSpeedInvalidRL. */
    uint8 CPXcp_WheelSpeedInvalidRL;
    /** WheelSpeedInvalidRR. */
    uint8 CPXcp_WheelSpeedInvalidRR;
    /** TimeStampCountFL. */
    uint8 CPXcp_TimeStampCountFL;
    /** TimeStampCountFR. */
    uint8 CPXcp_TimeStampCountFR;
    /** TimeStampCountRL. */
    uint8 CPXcp_TimeStampCountRL;
    /** TimeStampCountRR. */
    uint8 CPXcp_TimeStampCountRR;
    /** Number of cogs in FL wheel cog buffer. */
    uint8 CPXcp_WheelCogBufferCounterFL;
    /** Number of cogs in FR wheel cog buffer. */
    uint8 CPXcp_WheelCogBufferCounterFR;
    /** Number of cogs in RL wheel cog buffer. */
    uint8 CPXcp_WheelCogBufferCounterRL;
    /** Number of cogs in RR wheel cog buffer. */
    uint8 CPXcp_WheelCogBufferCounterRR;
    /** The main state of CogPacker SW-C packer task. */
    uint8 CPXcp_PackerState;
    /** 0 - N-1, where N is the number of RTE slots per 100 ms. */
    uint8 CPXcp_ExecutionSlot;
    /** Memory initialized flag. */
    uint8 CPXcp_MemoryInitialized;
    /** Sensor error flag. */
    uint8 CPXcp_SensorError;
    /** Buffer error flag. */
    uint8 CPXcp_BufferError;
    /** The packing shift used for last 100ms packing. */
    uint8 CPXcp_PackingShift;
    /** The index of the message buffer currently being written to. */
    uint8 CPXcp_WriteBufferIndex;
    /** The index of the message buffer currently being read from. */
    uint8 CPXcp_ReadBufferIndex;
    /** The state for the sender task. */
    uint8 CPXcp_SenderState;
    /** The sequence counter in the data header. */
    uint8 CPXcp_SenderSequenceCounter;
    /** 1 if last attempt to send message over RTE failed. */
    uint8 CPXcp_SenderRTESendError;
    /** The data header of the last sent bus message. */
    uint8 CPXcp_SenderBusMessageHeader;
    /** The bus message containing the last sent packed data. */
    uint8 CPXcp_SenderBusMessage[CPXCP_SENDER_BUS_MESSAGE_SIZE];
} typeCPSwcXcpVars;

extern typeCPSwcXcpVars CogPackerSwcXcpVars;
/* XCP ASAM measurements begin. */

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_IgnitionOn*/
/*MODEL_NAME=CPXcp_IgnitionOn*/
/*DATA_TYPE=boolean*/
/*COMMENT=IgnitionOn.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFL*/
/*MODEL_NAME=CPXcp_WheelSpeedInvalidFL*/
/*DATA_TYPE=uint8*/
/*COMMENT=WheelSpeedInvalidFL.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidFR*/
/*MODEL_NAME=CPXcp_WheelSpeedInvalidFR*/
/*DATA_TYPE=uint8*/
/*COMMENT=WheelSpeedInvalidFR.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRL*/
/*MODEL_NAME=CPXcp_WheelSpeedInvalidRL*/
/*DATA_TYPE=uint8*/
/*COMMENT=WheelSpeedInvalidRL.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelSpeedInvalidRR*/
/*MODEL_NAME=CPXcp_WheelSpeedInvalidRR*/
/*DATA_TYPE=uint8*/
/*COMMENT=WheelSpeedInvalidRR.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_TimeStampCountFL*/
/*MODEL_NAME=CPXcp_TimeStampCountFL*/
/*DATA_TYPE=uint8*/
/*COMMENT=TimeStampCountFL.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_TimeStampCountFR*/
/*MODEL_NAME=CPXcp_TimeStampCountFR*/
/*DATA_TYPE=uint8*/
/*COMMENT=TimeStampCountFR.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_TimeStampCountRL*/
/*MODEL_NAME=CPXcp_TimeStampCountRL*/
/*DATA_TYPE=uint8*/
/*COMMENT=TimeStampCountRL.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_TimeStampCountRR*/
/*MODEL_NAME=CPXcp_TimeStampCountRR*/
/*DATA_TYPE=uint8*/
/*COMMENT=TimeStampCountRR.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFL*/
/*MODEL_NAME=CPXcp_WheelCogBufferCounterFL*/
/*DATA_TYPE=uint8*/
/*COMMENT=Number of cogs in FL wheel cog buffer.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterFR*/
/*MODEL_NAME=CPXcp_WheelCogBufferCounterFR*/
/*DATA_TYPE=uint8*/
/*COMMENT=Number of cogs in FR wheel cog buffer.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRL*/
/*MODEL_NAME=CPXcp_WheelCogBufferCounterRL*/
/*DATA_TYPE=uint8*/
/*COMMENT=Number of cogs in RL wheel cog buffer.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WheelCogBufferCounterRR*/
/*MODEL_NAME=CPXcp_WheelCogBufferCounterRR*/
/*DATA_TYPE=uint8*/
/*COMMENT=Number of cogs in RR wheel cog buffer.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_PackerState*/
/*MODEL_NAME=CPXcp_PackerState*/
/*DATA_TYPE=uint8*/
/*COMMENT=The main state of CogPacker SW-C packer task.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_ExecutionSlot*/
/*MODEL_NAME=CPXcp_ExecutionSlot*/
/*DATA_TYPE=uint8*/
/*COMMENT=0 - N-1, where N is the number of RTE slots per 100 ms.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_MemoryInitialized*/
/*MODEL_NAME=CPXcp_MemoryInitialized*/
/*DATA_TYPE=uint8*/
/*COMMENT=Memory initialized flag.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x2*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SensorError*/
/*MODEL_NAME=CPXcp_SensorError*/
/*DATA_TYPE=uint8*/
/*COMMENT=Sensor error flag.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_BufferError*/
/*MODEL_NAME=CPXcp_BufferError*/
/*DATA_TYPE=uint8*/
/*COMMENT=Buffer error flag.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_PackingShift*/
/*MODEL_NAME=CPXcp_PackingShift*/
/*DATA_TYPE=uint8*/
/*COMMENT=The packing shift used for last 100ms packing.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_WriteBufferIndex*/
/*MODEL_NAME=CPXcp_WriteBufferIndex*/
/*DATA_TYPE=uint8*/
/*COMMENT=The index of the message buffer currently being written to.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_ReadBufferIndex*/
/*MODEL_NAME=CPXcp_ReadBufferIndex*/
/*DATA_TYPE=uint8*/
/*COMMENT=The index of the message buffer currently being read from.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderState*/
/*MODEL_NAME=CPXcp_SenderState*/
/*DATA_TYPE=uint8*/
/*COMMENT=The state for the sender task.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x4*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderSequenceCounter*/
/*MODEL_NAME=CPXcp_SenderSequenceCounter*/
/*DATA_TYPE=uint8*/
/*COMMENT=The sequence counter in the data header.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderRTESendError*/
/*MODEL_NAME=CPXcp_SenderRTESendError*/
/*DATA_TYPE=uint8*/
/*COMMENT=1 if last attempt to send message over RTE failed.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessageHeader*/
/*MODEL_NAME=CPXcp_SenderBusMessageHeader*/
/*DATA_TYPE=uint8*/
/*COMMENT=The data header of the last sent bus message.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[0]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_0*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[1]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_1*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[2]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_2*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[3]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_3*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[4]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_4*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[5]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_5*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[6]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_6*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[7]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_7*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[8]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_8*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[9]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_9*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[10]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_10*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[11]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_11*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[12]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_12*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[13]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_13*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[14]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_14*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[15]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_15*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[16]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_16*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[17]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_17*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[18]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_18*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[19]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_19*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[20]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_20*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[21]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_21*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[22]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_22*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[23]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_23*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[24]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_24*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[25]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_25*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[26]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_26*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[27]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_27*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[28]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_28*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[29]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_29*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[30]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_30*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[31]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_31*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[32]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_32*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[33]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_33*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[34]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_34*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[35]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_35*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[36]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_36*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[37]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_37*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[38]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_38*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[39]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_39*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[40]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_40*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[41]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_41*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[42]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_42*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[43]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_43*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[44]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_44*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[45]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_45*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[46]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_46*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/*[[MEASUREMENT*/
/*NAME=CogPackerSwcXcpVars.CPXcp_SenderBusMessage[47]*/
/*MODEL_NAME=CPXcp_SenderBusMessage_47*/
/*DATA_TYPE=uint8*/
/*COMMENT=The bus message containing the last sent packed data.*/
/*FORMULA=NF_IDENTITY*/
/*MINBORDER=0.0*/
/*MAXBORDER=255.0*/
/*MTEVENT=c_MT_Default_Task_x1*/
/*]]MEASUREMENT*/

/* XCP ASAM measurements end. */

#endif /* COGPACKER_SWC_XCP_VARS_AUTO_H */

/** @}  */
