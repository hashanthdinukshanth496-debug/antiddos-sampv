#include "packet_filter.h"
#include "../plugin_globals.h"
#include "../security/security_code.h"
#include "../whitelist/ip_whitelist.h"

bool IsGoodPongLength(size_t length)
{
	return
		length >= sizeof(unsigned char) + sizeof(RakNetTime) &&
		length < sizeof(unsigned char) + sizeof(RakNetTime) + MAX_OFFLINE_DATA_LENGTH;
}

#if _WIN32
#define REQUIRE_BYTESWAP
#endif

#if __linux
//#define REQUIRE_BYTESWAP
#endif

unsigned long asfa_swapbytes(unsigned long bytes)
{
#ifdef REQUIRE_BYTESWAP
#ifdef _WIN32
	return _byteswap_ulong(bytes);
#else
	return __builtin_bswap32(bytes);
#endif
#else
	return bytes;
#endif
}

void PLUGIN_STDCALL HandleSocketReceiveFromConnectedPlayer(void* _this, const char* data, int length, PlayerID playerId, void* messageHandlerList, int MTUSize)
{
	in_addr in;
	in.s_addr = playerId.binaryAddress;
	if (playerId.binaryAddress != 0x100007F)
	{
		static int timer = 0;
		if (GetTickCount() - timer > 150)
		{
			if ((unsigned char)data[0] == 0)
			{
				if (length != 77 && length != 5 && MTUSize != 576)
				{
					return;
				}
			}
			if ((unsigned char)data[0] == -29)
			{
				if (length != 3 && MTUSize != 576)
				{
					return;
				}
			}
			if ((unsigned char)data[0] == -25)
			{
				if (data[1] != 3 && MTUSize != 576)
				{
					return;
				}
			}
			if ((unsigned char)data[0] == -30)
			{
				if (data[1] != 5 && MTUSize != 576)
				{
					return;
				}
			}
			if ((unsigned char)data[0] == 1)
			{
				if (length != 30 && length != 77 && MTUSize != 576)
				{
					return;
				}
			}
			timer = GetTickCount();
		}
	}



	RealHandleSocketReceiveFromConnectedPlayer(_this, data, length, playerId, messageHandlerList, MTUSize);
}

void PLUGIN_STDCALL DetouredProcessNetworkPacket(unsigned int binaryAddress, unsigned short port, const char* data, int length, void* rakPeer)
{
	static char ping[5] = { ID_PING, 0, 0, 0, 0 };
	in_addr in;
	in.s_addr = binaryAddress;

	if (binaryAddress != 0x100007F)
	{
		if ((unsigned char)data[0] == -29)
		{
			if (length != 3)
			{
				return;
			}
		}
		if ((unsigned char)data[0] == -27)
		{
			if (data[1] != 3)
			{
				return;
			}
		}




		unsigned int ip_data[2] = { asfa_swapbytes(binaryAddress), port };
		if (ip_whitelist.find(*(unsigned long long*)ip_data) == ip_whitelist.end())
		{
			if (data[0] == ID_PONG && IsGoodPongLength(length) && (*(unsigned long*)(data + 1)) == ComputeSecurityCode(binaryAddress, port))
			{
				ip_whitelist[*(unsigned long long*)ip_data] = time(NULL);
			}
			else
			{
				(*(int*)(ping + 1)) = ComputeSecurityCode(binaryAddress, port);
				RealSocketLayerSendTo((void*)pSocketLayerObject, *pRakServerSocket, (const char*)ping, 5, binaryAddress, port);
			}
			return;
		}
	}
	RealProcessNetworkPacket(binaryAddress, port, data, length, rakPeer);
}
