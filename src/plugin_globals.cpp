#include "plugin_globals.h"

FPTR_SocketLayerSendTo RealSocketLayerSendTo = nullptr;
FPTR_ProcessNetworkPacket RealProcessNetworkPacket = nullptr;
FPTR_HandleSocketReceiveFromConnectedPlayer RealHandleSocketReceiveFromConnectedPlayer = nullptr;

DWORD iRealHandleSocketReceiveFromConnectedPlayer = 0;
DWORD iRealProcessNetworkPacket = 0;
DWORD iSocketLayerSendTo = 0;

void* pRakServer = nullptr;
SOCKET* pRakServerSocket = nullptr;
void* pSocketLayerObject = nullptr;

int Flood_time[MAX_PLAYERS];
char Flood_ip[MAX_PLAYERS][16 + 1];

unsigned long long PlayerIPSET[MAX_PLAYERS];

void** gppData = nullptr;
