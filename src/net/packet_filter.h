#pragma once

#include "../common.h"

// ---------------------------------------------------------------------------
// net/packet_filter.h
// The two detoured RakNet handlers: connected-player packet sanity checks
// (HandleSocketReceiveFromConnectedPlayer) and the offline IP-spoof/auth
// challenge gate (DetouredProcessNetworkPacket).
// ---------------------------------------------------------------------------

bool IsGoodPongLength(size_t length);
unsigned long asfa_swapbytes(unsigned long bytes);

void PLUGIN_STDCALL HandleSocketReceiveFromConnectedPlayer(void* _this, const char* data, int length, PlayerID playerId, void* messageHandlerList, int MTUSize);
void PLUGIN_STDCALL DetouredProcessNetworkPacket(unsigned int binaryAddress, unsigned short port, const char* data, int length, void* rakPeer);
