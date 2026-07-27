#pragma once

// ---------------------------------------------------------------------------
// common.h
// Platform macros, shared structs/typedefs and constants used across every
// module of the antiddos-samp plugin.
// ---------------------------------------------------------------------------

#ifdef _WIN32

#define PLUGIN_THISCALL __thiscall
#define PLUGIN_STDCALL __stdcall
#define PLUGIN_CDECL __cdecl

#include <windows_compat.h>
#include <intrin.h>
#include <bcrypt.h>

#else

#define PLUGIN_THISCALL
#define PLUGIN_STDCALL
#define PLUGIN_CDECL
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

typedef unsigned long DWORD;
typedef int SOCKET;
typedef unsigned char BYTE;

#endif

#include "sampgdk.h"

struct PlayerID
{
	unsigned int binaryAddress;
	unsigned short port;

	PlayerID& operator = (const PlayerID& input)
	{
		binaryAddress = input.binaryAddress;
		port = input.port;
		return *this;
	}

	bool operator==(const PlayerID& right) const;
	bool operator!=(const PlayerID& right) const;
	bool operator > (const PlayerID& right) const;
	bool operator < (const PlayerID& right) const;
};

typedef int(PLUGIN_THISCALL* FPTR_SocketLayerSendTo)(void* pSocketLayerObj, SOCKET s, const char* data, int length, unsigned int binaryAddress, unsigned short port);
typedef void(PLUGIN_STDCALL* FPTR_ProcessNetworkPacket)(unsigned int binaryAddress, unsigned short port, const char* data, int length, void* rakPeer);
typedef void(PLUGIN_STDCALL* FPTR_HandleSocketReceiveFromConnectedPlayer)(void* _this, const char* data, int length, PlayerID playerId, void* messageHandlerList, int MTUSize);

enum PacketEnumeration
{
	ID_INTERNAL_PING = 6,
	ID_PING,
	ID_PING_OPEN_CONNECTIONS,
	ID_CONNECTED_PONG,
	ID_REQUEST_STATIC_DATA,
	ID_CONNECTION_REQUEST,
	ID_AUTH_KEY,
	ID_BROADCAST_PINGS = 14,
	ID_SECURED_CONNECTION_RESPONSE,
	ID_SECURED_CONNECTION_CONFIRMATION,
	ID_RPC_MAPPING,
	ID_SET_RANDOM_NUMBER_SEED = 19,
	ID_RPC,
	ID_RPC_REPLY,
	ID_DETECT_LOST_CONNECTIONS = 23,
	ID_OPEN_CONNECTION_REQUEST,
	ID_OPEN_CONNECTION_REPLY,
	ID_OPEN_CONNECTION_COOKIE,
	ID_RSA_PUBLIC_KEY_MISMATCH = 28,
	ID_CONNECTION_ATTEMPT_FAILED,
	ID_NEW_INCOMING_CONNECTION = 30,
	ID_NO_FREE_INCOMING_CONNECTIONS = 31,
	ID_DISCONNECTION_NOTIFICATION,
	ID_CONNECTION_LOST,
	ID_CONNECTION_REQUEST_ACCEPTED,
	ID_CONNECTION_BANNED = 36,
	ID_INVALID_PASSWORD,
	ID_MODIFIED_PACKET,
	ID_PONG,
	ID_TIMESTAMP,
	ID_RECEIVED_STATIC_DATA,
	ID_REMOTE_DISCONNECTION_NOTIFICATION,
	ID_REMOTE_CONNECTION_LOST,
	ID_REMOTE_NEW_INCOMING_CONNECTION,
	ID_REMOTE_EXISTING_CONNECTION,
	ID_REMOTE_STATIC_DATA,
	ID_ADVERTISE_SYSTEM = 55,
};

static const size_t PLUGIN_DATA_RAKSERVER = 0xE2;	// RakServerInterface* PluginGetRakServer()
static const size_t MAX_OFFLINE_DATA_LENGTH = 400; //correctly

typedef unsigned int RakNetTime;
typedef long long RakNetTimeNS;
