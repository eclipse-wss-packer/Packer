/* This is just dummy RTE files. Shall be replaced with correct RTE files by user. */
#ifndef RTE_TYPE_H
#define RTE_TYPE_H

#include "Platform_Types.h"

#define RTE_E_OK      ((Std_ReturnType) 0u)
#define RTE_E_INVALID ((Std_ReturnType) 1u)

/**********************************************************************************************************************
 * Data type definitions
 *********************************************************************************************************************/
typedef uint8 Std_ReturnType;

#define Rte_TypeDef_NdTiStamp1
typedef uint32 NdTiStamp1[50];

#define Rte_TypeDef_WssMsgDataArray
typedef uint8 WssMsgDataArray[48];

#define Rte_TypeDef_DevErrSt2
typedef uint8 DevErrSt2;

#define Rte_TypeDef_Dcm_NegativeResponseCodeType
typedef uint8 Dcm_NegativeResponseCodeType;

#define Rte_TypeDef_Dcm_OpStatusType
typedef uint8 Dcm_OpStatusType;

#define Rte_TypeDef_FlagSts1
typedef uint8 FlagSts1;

#define Rte_TypeDef_WhlSpdEdge1
typedef struct
{
    uint8 NrOfEdge;
    DevErrSt2 St;
    NdTiStamp1 TiStamp;
} WhlSpdEdge1;

#endif /* !RTE_TYPE_H */
