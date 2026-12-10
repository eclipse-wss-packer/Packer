/* This is just dummy RTE files. Shall be replaced with correct RTE files by user. */

#ifndef RTE_CogPackerSwc_TYPE_H
#define RTE_CogPackerSwc_TYPE_H

#include "Rte_Type.h"

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

    typedef P2FUNC(void, RTE_CODE, Rte_EnterFP_CogPackerSwc_CPBufferEA)(void);
    typedef P2FUNC(void, RTE_CODE, Rte_ExitFP_CogPackerSwc_CPBufferEA)(void);
    typedef P2FUNC(VAR(Std_ReturnType, AUTOMATIC), RTE_CODE,
                   Rte_WriteFP_CogPackerSwc_WSSMsgInterface1_WssMsgData)(P2CONST(uint8, AUTOMATIC, RTE_APPL_DATA) data);

#ifndef NDSWC_FLAG_NO
#define NDSWC_FLAG_NO (0U)
#endif /* !NDSWC_FLAG_NO */

#ifndef NDSWC_FLAG_YES
#define NDSWC_FLAG_YES (1U)
#endif /* !NDSWC_FLAG_YES */

#ifndef NDSWC_FLAG_UNKNOWN
#define NDSWC_FLAG_UNKNOWN (2U)
#endif /* !NDSWC_FLAG_UNKNOWN */

#ifndef NDSWC_FLAG_ERROR
#define NDSWC_FLAG_ERROR (3U)
#endif /* !NDSWC_FLAG_ERROR */

#ifndef NoFlt
#define NoFlt (0U)
#endif /* !NoFlt */

#ifndef Flt
#define Flt (1U)
#endif /* !Flt */

#ifndef DCM_INITIAL
#define DCM_INITIAL (0U)
#endif /* !DCM_INITIAL */

#ifndef DCM_PENDING
#define DCM_PENDING (1U)
#endif /* !DCM_PENDING */

#ifndef DCM_E_CONDITIONSNOTCORRECT
#define DCM_E_CONDITIONSNOTCORRECT (34U)
#endif /* !DCM_E_CONDITIONSNOTCORRECT */

#ifdef __cplusplus
} /* extern C */
#endif /* __cplusplus */

#endif /* !RTE_CogPackerSwc_TYPE_H */
