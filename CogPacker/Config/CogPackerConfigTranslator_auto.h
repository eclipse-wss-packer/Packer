/**
 * @addtogroup CogPacker
 * @{
 * @file CogPackerConfigTranslator_auto.h
 * @brief  Config Translator to handle CONFIG_* defines in CogPacker
 * @author NIRA Dynamics AB
 * @copyright NIRA Dynamics AB
 */

#ifndef COG_PACKER_CONFIG_TRANSLATOR_AUTO_H_
#define COG_PACKER_CONFIG_TRANSLATOR_AUTO_H_

/** @brief The incoming timer resolution of the WSS tics. */
#define COGPACKER_INPUT_TIMER_RESOLUTION         250
/** @brief The incoming timer overflow of the WSS tics. */
#define COGPACKER_INPUT_TIMER_OVERFLOW         65536
/** @brief The outgoing timer resolution of the CogPacker tics. */
#define COGPACKER_OUTPUT_TIMER_RESOLUTION        250
/** @brief The outgoing timer overflow of the CogPacker tics. */
#define COGPACKER_OUTPUT_TIMER_OVERFLOW        65536

#endif /* COG_PACKER_CONFIG_TRANSLATOR_AUTO_H_ */

/** @} */
