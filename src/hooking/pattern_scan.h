#pragma once

#include "../common.h"

// ---------------------------------------------------------------------------
// hooking/pattern_scan.h
// Byte-pattern ("IDA-style") memory scanning used on Windows to locate the
// RakNet functions to hook, since their addresses shift between builds.
// ---------------------------------------------------------------------------

bool memory_compare(const BYTE* data, const BYTE* pattern, const char* mask);
DWORD FindPattern(char* pattern, char* mask);
