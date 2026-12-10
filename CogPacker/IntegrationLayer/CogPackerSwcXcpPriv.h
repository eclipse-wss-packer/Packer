/***************************************************************************/
/*  Header document                                                        */
/***************************************************************************/
/*                                                                         */
/*  File name:           CogPackerSwcXcpPriv.h                               */
/*                                                                         */
/*  Author:              NIRA Dynamics AB, copyright 2026.                   */
/*                       All rights reserved.                              */
/*                                                                         */
/*  Description:                                                           */
/*   Private declarations for CogPacker XCP copies.                         */
/***************************************************************************/
/**
 *  @file CogPackerSwcXcpPriv.h
 *  @brief Private declarations for CogPacker XCP copies.
 */

#if !defined(COGPACKERSWCXCPPRIV_H)
#define COGPACKERSWCXCPPRIV_H

#include "CogPacker.h"

#if defined(CONFIG_CP_MAXIMUM_XCP)
ND_STATIC void CogPackerSwcXcp_CopyWheelCogBuffer(UINT8* Destination, const UINT8* Source);
#endif

#endif /* COGPACKERSWCXCPPRIV_H */
