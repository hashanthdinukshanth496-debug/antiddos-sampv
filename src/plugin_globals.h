#pragma once

#include "common.h"

// ---------------------------------------------------------------------------
// plugin_globals.h
// Shared mutable state that used to be scattered as free globals in
// ---------------------------------------------------------------------------

extern FPTR_SocketLayerSendTo RealSocketLayerSendTo;
extern FPTR_ProcessNetworkPacket RealProcessNetworkPacket;
extern FPTR_HandleSocketReceiveFromConnectedPlayer RealHandleSocketReceiveFromConnectedPlayer;

extern DWORD iRealHandleSocketReceiveFromConnectedPlayer;
extern DWORD iRealProcessNetworkPacket;
extern DWORD iSocketLayerSendTo;

extern void* pRakServer;
extern SOCKET* pRakServerSocket;
extern void* pSocketLayerObject;

extern int Flood_time[MAX_PLAYERS];
extern char Flood_ip[MAX_PLAYERS][16 + 1];

extern unsigned long long PlayerIPSET[MAX_PLAYERS];

extern void* pAMXFunctions;

extern void** gppData;
