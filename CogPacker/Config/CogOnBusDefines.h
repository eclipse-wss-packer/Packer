#if !defined(COGONBUSDEFINES_H)
#define COGONBUSDEFINES_H

/** @addtogroup General
 *  @{
 *  @file CogOnBusDefines.h
 *  @brief This file contains common public definitions of NDSuite/CogPacker.
 *  @author NIRA Dynamics AB
 *  @copyright NIRA Dynamics AB
 */

#include "CogPackerDefines.h"

/** @brief Number of messages in CogPacker message buffer.*/
#define COGONBUS_MSGS_PER_100_MS (CONFIG_COGONBUS_BUF_SIZE_PER_100_MS / CONFIG_COGONBUS_MSG_SIZE)

/** @brief Number of messages per NDS execution cycle.*/
#define COGONBUS_MSGS_PER_CYCLE (ND_CYCLE_TIME / CONFIG_COGONBUS_MESSAGE_CYCLE_TIME)

/** @brief CogPacker header size.*/
// (1 Byte for number of cogs, 4 bits for the shift, 4 bits for the number of bits per delta delta cog) * 4 wheels.
#define COGONBUS_HEADER_SIZE 8

/** @brief The data size of the message stream. */
#define COGONBUS_DATA_SIZE (CONFIG_COGONBUS_BUF_SIZE_PER_100_MS - COGONBUS_MSGS_PER_100_MS - COGONBUS_HEADER_SIZE)

/** @brief Size of the wheel speed buffer. */
#define COGONBUS_WSS_EDGE_BUFFER_SIZE ((5 * ND_CYCLE_TIME) / 2)

/* ND_CYCLE_TIME must be an even multiple of CONFIG_COGONBUS_MESSAGE_CYCLE_TIME. */
ND_STATIC_ASSERT((ND_CYCLE_TIME % CONFIG_COGONBUS_MESSAGE_CYCLE_TIME) == 0, _ND_COGONBUS_DEFS_0);

/* There must be time to send all messages per 100 ms. */
ND_STATIC_ASSERT((100 / CONFIG_COGONBUS_MESSAGE_CYCLE_TIME) >= COGONBUS_MSGS_PER_100_MS, _ND_COGONBUS__DEFS_1);

/* The message size must be an even multiple of the buffer size. */
ND_STATIC_ASSERT((CONFIG_COGONBUS_BUF_SIZE_PER_100_MS % CONFIG_COGONBUS_MSG_SIZE) == 0, _ND_COGONBUS__DEFS_2);

/** @brief The input delay due to bus. */
#define COGONBUS_INPUT_DELAY_BUF_SIZE 2

#define COGONBUS_HEADER_BITS_NUMBER_OF_COGS 8U
#define COGONBUS_HEADER_BITS_PACKING_SHIFT  4U
#define COGONBUS_HEADER_BITS_PACKING_BITS   4U

#define COGONBUS_DATA_BITS_LEADING_COGS 16U

/** @brief  Size of COG buffer in CogPacker. */
// The cog buffer internally in the CogPacker is designed for
// speeds over 300 km/h in a vehicle with 48 cogs and 0.3 m
// wheel radius if cogs are processed each 100ms. (48[cogs]
// /(0.3[m]*2*pi)*300[km/h]/3.6)/10 = 212[cogs] < COGONBUS_BUFFER_LENGTH
// = 240[cogs]. 240 = 1.2*COGONBUS_BUFFER_LENGTH(NO_DATALOG).
#define COGONBUS_BUFFER_LENGTH                  240U
/** @brief Sequence counter is not available. */
#define COGONBUS_SEQUENCE_COUNTER_NOT_AVAILABLE 127U
/** @brief Error value for sensor error. */
#define COGONBUS_ERROR_VALUE_SENSOR             255U
/** @brief Error value for number of tics in the buffer. */
#define COGONBUS_ERROR_VALUE_BUFFER             253U
/** @brief Error bit for sensor error. */
#define COGONBUS_ERROR_BIT_SENSOR               0U
/** @brief Error bit for packing shift at max value. */
#define COGONBUS_ERROR_BIT_PACKSHIFT            4U
/** @brief Error bit for buffer full. */
#define COGONBUS_ERROR_BIT_BUFFER               8U

/**  Error bit 12 not used. */
/**  Error bit 13 not used. */

/** @brief Error bit for message stream error. */
#define COGONBUS_ERROR_BIT_MSG_STREAM          14U
/** @brief Error bit for no message received */
#define COGONBUS_ERROR_BIT_NO_WSS_MSG_RECEIVED 15U
/**  @brief The error bit in the message header **/
#define COGONBUS_MSG_HEADER_BITS_ERROR         0x80U
/**  @brief The counter bits in the message header **/
#define COGONBUS_MSG_HEADER_BITS_COUNTER       0x7FU
/**  @brief The max allowed packing shift **/
#define COGONBUS_PACKING_MAX_SHIFT             15U

#endif // !defined(COGONBUSDEFINES_H)
/**  @} */
