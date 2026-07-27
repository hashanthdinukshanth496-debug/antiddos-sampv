#include "fnv_hash.h"

/*
* 32 bit magic FNV-1a prime
*/
#define FNV_32_PRIME ((unsigned long)0x01000193)

/*
* fnv_32a_buf - perform a 32 bit Fowler/Noll/Vo FNV-1a hash on a buffer
*
* input:
*	buf	- start of buffer to hash
*	len	- length of buffer in octets
*	hval	- previous hash value or 0 if first call
*
* returns:
*	32 bit hash as a static hash type
*
*/
unsigned long fnv_32a_buf(void* buf, size_t len, unsigned long hval)
{
	unsigned char* bp = (unsigned char*)buf;
	unsigned char* be = bp + len;

	/*
	* FNV-1a hash each octet in the buffer
	*/
	while (bp < be) {

		/* xor the bottom with the current octet */
		hval ^= (unsigned long)*bp++;

		/* multiply by the 32 bit FNV magic prime mod 2^32 */
#if defined(NO_FNV_GCC_OPTIMIZATION)
		hval *= FNV_32_PRIME;
#else
		hval += (hval << 1) + (hval << 4) + (hval << 7) + (hval << 8) + (hval << 24);
#endif
	}

	/* return our new hash value */
	return hval;
}


/*
* fnv_32a_str - perform a 32 bit Fowler/Noll/Vo FNV-1a hash on a string
*
* input:
*	str	- string to hash
*	hval	- previous hash value or 0 if first call
*
* returns:
*	32 bit hash as a static hash type
*
*/
unsigned long fnv_32a_str(char* str, unsigned long hval)
{
	unsigned char* s = (unsigned char*)str;

	/*
	* FNV-1a hash each octet in the buffer
	*/
	while (*s) {

		/* xor the bottom with the current octet */
		hval ^= (unsigned long)*s++;

		/* multiply by the 32 bit FNV magic prime mod 2^32 */
#if defined(NO_FNV_GCC_OPTIMIZATION)
		hval *= FNV_32_PRIME;
#else
		hval += (hval << 1) + (hval << 4) + (hval << 7) + (hval << 8) + (hval << 24);
#endif
	}

	/* return our new hash value */
	return hval;
}
