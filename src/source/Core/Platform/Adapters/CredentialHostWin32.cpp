// Saved logins on Windows use AES-256-GCM keyed from the computer name (OpenSslCredentials.cpp).
// Legacy DPAPI migration (CryptUnprotectData) is intentionally disabled so Main.exe does not
// import CryptUnprotectData without CryptProtectData, a common AV/cloud-scanner infostealer heuristic.
#include "stdafx.h"

#include "Core/Platform/Adapters/OpenSslCredentials.h"
#include "Core/Platform/PlatformCrypto.h"

#include <openssl/crypto.h>

bool CredentialHostKeyMaterial(std::string& material)
{
    char hostname[256] = {};
    DWORD hostnameSize = sizeof(hostname);
    if (!GetComputerNameA(hostname, &hostnameSize))
    {
        return false;
    }
    material.assign(hostname, hostnameSize);
    OPENSSL_cleanse(hostname, sizeof(hostname));
    return true;
}

bool mu_decrypt_legacy_blob(const void*, std::size_t, std::vector<std::uint8_t>& output)
{
    output.clear();
    return false;
}
