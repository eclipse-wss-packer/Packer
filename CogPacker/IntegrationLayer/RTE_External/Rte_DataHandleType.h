/* This is just dummy RTE files. Shall be replaced with correct RTE files by user. */

#ifndef RTE_DATA_HANDLE_TYPE_H
#define RTE_DATA_HANDLE_TYPE_H

#include "Rte_Type.h"

typedef struct
{
    FlagSts1 value;
} Rte_DE_CPFlagSts1;

typedef struct
{
    WhlSpdEdge1 value;
} Rte_DE_WhlSpdEdge1;

typedef struct
{
    Rte_DE_WhlSpdEdge1 rbuf0;
    Rte_DE_WhlSpdEdge1 rbuf1;
    Rte_DE_WhlSpdEdge1 rbuf2;
    Rte_DE_WhlSpdEdge1 rbuf3;
    Rte_DE_CPFlagSts1 rbuf4;
} Rte_TDB_dummyTask;

#endif /* !RTE_DATA_HANDLE_TYPE_H */
