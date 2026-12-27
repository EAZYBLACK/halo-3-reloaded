// port/sdk/input (all hosts): the encryption of the text chat between a machine and the session's host
// (tu/networkinglibxbox/text_chat.cpp): X25519 key agreement (RFC 7748) and ChaCha20-Poly1305 (RFC 8439). It keeps the
// text from who only listens (a relay, the network between); the machines do not prove who they are, and the host reads
// what it passes on.
#ifndef PORT_INPUT_TEXT_CHAT_CRYPT_H
#define PORT_INPUT_TEXT_CHAT_CRYPT_H

#include "../runtime/port_abi.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_TEXT_CHAT_KEY_SIZE = 32,
    PORT_TEXT_CHAT_TAG_SIZE = 16,
};

// A new random key pair.
PORT_MS_ABI void port_text_chat_make_keys(unsigned char *secret, unsigned char *shown);
// The keys for what this machine sends to and receives from the one that showed `other`. Returns 0 for a bad key.
PORT_MS_ABI int port_text_chat_agree(const unsigned char *secret, const unsigned char *shown, const unsigned char *other,
    unsigned char *send_key, unsigned char *receive_key);
// In place. A key never takes the same counter twice.
PORT_MS_ABI void port_text_chat_encrypt(const unsigned char *key, unsigned int counter, void *data, unsigned int size,
    unsigned char *tag);
// Returns 0, the data as it was, when it is not what the key's owner encrypted.
PORT_MS_ABI int port_text_chat_decrypt(const unsigned char *key, unsigned int counter, void *data, unsigned int size,
    const unsigned char *tag);

#ifdef __cplusplus
}
#endif

#endif
