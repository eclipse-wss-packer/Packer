/**
 * @addtogroup CogPackerSwc
 * @{
 * @file CogPackerSignals_auto.h
 * @brief This file contains the auto-generated public signal definitions of CogPacker.
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

/* Include guard. */
#if !defined(COGPACKER_SIGNALS_AUTO_H__)
#define COGPACKER_SIGNALS_AUTO_H__

#include "Rte_CogPackerSwc.h"

/**
 *  @brief Get the signal containing signal indicating if ignition is on.
 *
 *  Get the signal containing signal indicating if ignition is on.
 *
 *  @dcref CPSig_IgnitionOn
 */
#define COGPACKER_GET_SIGNAL_CPSIG_IGNITION_ON() ((Rte_IRead_CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv() == NDSWC_FLAG_YES))

/**
 *  @brief Get the signal containing time stamp count fl.
 *
 *  Get the signal containing time stamp count fl.
 *
 *  @dcref CPSig_TimeStampCountFL
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_FL() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->NrOfEdge)

/**
 *  @brief Get the signal containing time stamp count fr.
 *
 *  Get the signal containing time stamp count fr.
 *
 *  @dcref CPSig_TimeStampCountFR
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_FR() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->NrOfEdge)

/**
 *  @brief Get the signal containing time stamp count rl.
 *
 *  Get the signal containing time stamp count rl.
 *
 *  @dcref CPSig_TimeStampCountRL
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_RL() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->NrOfEdge)

/**
 *  @brief Get the signal containing time stamp count rr.
 *
 *  Get the signal containing time stamp count rr.
 *
 *  @dcref CPSig_TimeStampCountRR
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_COUNT_RR() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->NrOfEdge)

/**
 *  @brief Get the signal containing wheel speed invalid fl.
 *
 *  Get the signal containing wheel speed invalid fl.
 *
 *  @dcref CPSig_WheelSpeedInvalidFL
 */
#define COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_FL() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->St)

/**
 *  @brief Get the signal containing wheel speed invalid fr.
 *
 *  Get the signal containing wheel speed invalid fr.
 *
 *  @dcref CPSig_WheelSpeedInvalidFR
 */
#define COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_FR() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->St)

/**
 *  @brief Get the signal containing wheel speed invalid rl.
 *
 *  Get the signal containing wheel speed invalid rl.
 *
 *  @dcref CPSig_WheelSpeedInvalidRL
 */
#define COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_RL() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->St)

/**
 *  @brief Get the signal containing wheel speed invalid rr.
 *
 *  Get the signal containing wheel speed invalid rr.
 *
 *  @dcref CPSig_WheelSpeedInvalidRR
 */
#define COGPACKER_GET_SIGNAL_CPSIG_WHEEL_SPEED_INVALID_RR() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->St)

/**
 *  @brief Get the signal containing time stamp fl.
 *
 *  Get the signal containing time stamp fl.
 *
 *  @dcref CPSig_TimeStampFL
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_FL() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()->TiStamp)

/**
 *  @brief Get the signal containing time stamp fr.
 *
 *  Get the signal containing time stamp fr.
 *
 *  @dcref CPSig_TimeStampFR
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_FR() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()->TiStamp)

/**
 *  @brief Get the signal containing time stamp rl.
 *
 *  Get the signal containing time stamp rl.
 *
 *  @dcref CPSig_TimeStampRL
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_RL() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()->TiStamp)

/**
 *  @brief Get the signal containing time stamp rr.
 *
 *  Get the signal containing time stamp rr.
 *
 *  @dcref CPSig_TimeStampRR
 */
#define COGPACKER_GET_SIGNAL_CPSIG_TIME_STAMP_RR() (Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()->TiStamp)


#endif /* COGPACKER_SIGNALS_AUTO_H__ */

/** @}  */
