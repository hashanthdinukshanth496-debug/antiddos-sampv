#include "tick_count.h"

#ifdef linux
#include <time.h>

uint32_t GetTickCount()
{
	enum
	{
#ifdef CLOCK_BOOTTIME
		boot_time_id = CLOCK_BOOTTIME
#else
		boot_time_id = 7
#endif
	};
	struct timespec spec;
	clock_gettime(boot_time_id, &spec);
	return (uint32_t)(((uint64_t)spec.tv_sec) * 1000 + ((uint64_t)spec.tv_nsec) / 1000000);
}
#endif
