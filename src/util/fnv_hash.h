#pragma once

#include <cstddef>

// ---------------------------------------------------------------------------
// util/fnv_hash.h
// 32-bit FNV-1a hash helpers, carried over from the original single-file
// plugin. Not used by the current HMAC-SHA256 based security code, but kept
// as general-purpose utilities in case other parts of the codebase need a
// fast non-cryptographic hash.
// ---------------------------------------------------------------------------

unsigned long fnv_32a_buf(void* buf, size_t len, unsigned long hval);
unsigned long fnv_32a_str(char* str, unsigned long hval);
