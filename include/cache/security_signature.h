#ifndef CACHE_SECURITY_SIGNATURE_H
#define CACHE_SECURITY_SIGNATURE_H

// Defined in security_functions.cpp; used by the cache file and BLF verifiers.
extern "C" bool security_rsa_compute_and_verify_signature(const void *hash, void *rsa_signature);

#endif
