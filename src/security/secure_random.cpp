#include "secure_random.h"
#include "../common.h"

bool SecureRandomBytes(unsigned char* buffer, size_t len)
{
#ifdef _WIN32
	NTSTATUS status = BCryptGenRandom(NULL, buffer, (ULONG)len, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
	return status == 0; // STATUS_SUCCESS
#else
	int fd = open("/dev/urandom", O_RDONLY);
	if (fd < 0)
	{
		return false;
	}

	size_t total = 0;
	while (total < len)
	{
		ssize_t r = read(fd, buffer + total, len - total);
		if (r <= 0)
		{
			close(fd);
			return false;
		}
		total += (size_t)r;
	}

	close(fd);
	return true;
#endif
}
