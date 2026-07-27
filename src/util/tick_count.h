#pragma once

#include <cstdint>

// ---------------------------------------------------------------------------
// util/tick_count.h
// On Windows, GetTickCount() comes from windows_compat.h. On Linux, the plugin
// needs its own monotonic millisecond counter with the same name/signature,
// which is what this module provides.
// ---------------------------------------------------------------------------

#ifdef linux
uint32_t GetTickCount();
#endif
