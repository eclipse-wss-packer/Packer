/* This is just dummy RTE files. Shall be replaced with correct RTE files by user. */

#ifndef RTE_COGPACKERSWC_H
#define RTE_COGPACKERSWC_H

/*******************************************************
 ***
 *** Includes
 ***
 *******************************************************/

#include "Rte_CogPackerSwc_Type.h"
#include "Rte_DataHandleType.h"

/*******************************************************
 ***
 *** Constants
 ***
 *******************************************************/

#define RTE_E_DataServices_DidGetDiagInfo_E_NOT_OK  ((Std_ReturnType) 1)
#define RTE_E_DataServices_DidGetDiagInfo_E_PENDING ((Std_ReturnType) 10)

/*******************************************************
 ***
 *** Public Types
 ***
 *******************************************************/

struct Rte_CDS_CogPackerSwc
{
    P2VAR(Rte_DE_CPFlagSts1, AUTOMATIC, RTE_DATA) CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv;
    P2VAR(Rte_DE_WhlSpdEdge1, AUTOMATIC, RTE_DATA) CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe;
    P2VAR(Rte_DE_WhlSpdEdge1, AUTOMATIC, RTE_DATA) CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi;
    P2VAR(Rte_DE_WhlSpdEdge1, AUTOMATIC, RTE_DATA) CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe;
    P2VAR(Rte_DE_WhlSpdEdge1, AUTOMATIC, RTE_DATA) CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi;
    /* Exclusive Area Handles */
    Rte_EnterFP_CogPackerSwc_CPBufferEA Entry_CPBufferEA;
    Rte_ExitFP_CogPackerSwc_CPBufferEA Exit_CPBufferEA;
};
typedef struct Rte_CDS_CogPackerSwc Rte_CDS_CogPackerSwc;

/*******************************************************
 ***
 *** Instance Declarations
 ***
 *******************************************************/

extern CONSTP2CONST(struct Rte_CDS_CogPackerSwc, RTE_CONST, RTE_CONST) Rte_Inst_CogPackerSwc;

typedef CONSTP2CONST(struct Rte_CDS_CogPackerSwc, AUTOMATIC, RTE_CONST) Rte_Instance_CogPacker;

/*******************************************************
 ***
 *** API Mapping macros
 ***
 *******************************************************/

FUNC(Std_ReturnType, RTE_CODE) Rte_Write_CogPackerSwc_WssMsg_WssMsgData(P2CONST(uint8, AUTOMATIC, RTE_APPL_DATA) data);
FUNC(void, RTE_CODE) Rte_Enter_CogPackerSwc_CPBufferEA(void);
FUNC(void, RTE_CODE) Rte_Exit_CogPackerSwc_CPBufferEA(void);

#define Rte_Enter_CPBufferEA() (Rte_Enter_CogPackerSwc_CPBufferEA())
#define Rte_Exit_CPBufferEA()  (Rte_Exit_CogPackerSwc_CPBufferEA())
#define Rte_IRead_CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv()                                                                   \
    ((CONST(FlagSts1, RTE_DATA))(Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_ExecCtrlIgnActv_IgnActv->value))
#define Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe()                                                                  \
    ((P2CONST(WhlSpdEdge1, AUTOMATIC, RTE_DATA)) & (Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntLe->value))
#define Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi()                                                                  \
    ((P2CONST(WhlSpdEdge1, AUTOMATIC, RTE_DATA)) & (Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_WheelSpeeds_WhlSpdFrntRi->value))
#define Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe()                                                                    \
    ((P2CONST(WhlSpdEdge1, AUTOMATIC, RTE_DATA)) & (Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_WheelSpeeds_WhlSpdReLe->value))
#define Rte_IRead_CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi()                                                                    \
    ((P2CONST(WhlSpdEdge1, AUTOMATIC, RTE_DATA)) & (Rte_Inst_CogPackerSwc->CogPackerSwc_Execute_WheelSpeeds_WhlSpdReRi->value))
#define Rte_Write_WssMsg_WssMsgData(data) (Rte_Write_CogPackerSwc_WssMsg_WssMsgData(data))

/*******************************************************
 ***
 *** RE Prototypes
 ***
 *******************************************************/

FUNC(void, CogPackerSwc_CODE) CogPackerSwc_Execute(void);
FUNC(Std_ReturnType, CogPackerSwc_CODE)
CogPackerSwc_GetDiagInfo_ConditionCheckRead(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                                            P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
FUNC(Std_ReturnType, CogPackerSwc_CODE)
CogPackerSwc_GetDiagInfo_ReadData(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data);
FUNC(Std_ReturnType, CogPackerSwc_CODE)
CogPackerSwc_GetDiagInfo_ReadDataLength(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
                                        P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) DataLength);

#endif /* !RTE_COGPACKERSWC_H */
