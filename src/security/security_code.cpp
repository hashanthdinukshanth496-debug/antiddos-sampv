#include "security_code.h"
#include "secure_random.h"
#include "../crypto/sha256.h"

#include <mutex>
#include <cstring>

namespace
{
	unsigned char g_hmacKey[32];
	std::mutex g_hmacKeyMutex;
}

void RotateHmacKey(int timerid, void* param)
{
	unsigned char newKey[32];
	if (!SecureRandomBytes(newKey, sizeof(newKey)))
	{
		return;
	}

	std::lock_guard<std::mutex> lock(g_hmacKeyMutex);
	memcpy(g_hmacKey, newKey, sizeof(g_hmacKey));
}

unsigned long ComputeSecurityCode(unsigned int ulong_ip, unsigned short port)
{
	unsigned char msg[6];
	memcpy(msg, &ulong_ip, sizeof(ulong_ip));
	memcpy(msg + sizeof(ulong_ip), &port, sizeof(port));

	unsigned char mac[32];
	{
		std::lock_guard<std::mutex> lock(g_hmacKeyMutex);
		sha256_impl::hmac_sha256(g_hmacKey, sizeof(g_hmacKey), msg, sizeof(msg), mac);
	}

	unsigned long code;
	memcpy(&code, mac, sizeof(code));
	return code;
}
