#pragma once

// ---------------------------------------------------------------------------
// security/security_code.h
// Owns the secret HMAC key used to authenticate ID_PONG responses, and
// exposes the two operations the rest of the plugin needs: rotating the key
// (called from a SAMP SetTimer) and computing the challenge code for a given
// (ip, port) pair.
// ---------------------------------------------------------------------------

void RotateHmacKey(int timerid, void* param);

// Computes the HMAC-SHA256 based challenge/response code for a given
// (ip, port) pair. Thread-safe.
unsigned long ComputeSecurityCode(unsigned int ulong_ip, unsigned short port);
