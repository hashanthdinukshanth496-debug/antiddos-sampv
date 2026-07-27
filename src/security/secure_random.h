#pragma once

#include <cstddef>

// ---------------------------------------------------------------------------
// security/secure_random.h
// Cryptographically secure random bytes: BCryptGenRandom on Windows,
// /dev/urandom on Linux. Returns false if the underlying OS call fails, in
// which case the caller must NOT fall back to a weaker RNG (e.g. rand()).
// ---------------------------------------------------------------------------

bool SecureRandomBytes(unsigned char* buffer, size_t len);
