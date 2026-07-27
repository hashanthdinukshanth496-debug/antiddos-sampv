#pragma once

#include <cstddef>

// ---------------------------------------------------------------------------
// crypto/sha256.h
// Minimal, self-contained SHA-256 / HMAC-SHA256, implemented directly from
// the SHA-256 specification (FIPS 180-4) so the plugin has no external
// crypto dependency. Used to authenticate the ID_PONG anti-spoofing
// challenge/response.
// ---------------------------------------------------------------------------

namespace sha256_impl
{
	void sha256(const unsigned char* data, size_t len, unsigned char out[32]);

	void hmac_sha256(const unsigned char* key, size_t keyLen,
		const unsigned char* data, size_t dataLen, unsigned char out[32]);
}
