// Part of fdcx-hash (MPL-2.0), Copyright (c) 2026 FearDC Team.
// Minimal self-test: run FDCXHash over a fixed input and print the 32-byte digest.
// Purpose: confirm FDCXHash builds, runs, and is deterministic before it's wired into the PoW.
// The digest is pinned below; a change of seed or algorithm must fail here.
#include "fdcxhash.h"

#include <cstdint>
#include <cstdio>
#include <cstring>

static void print_hex(const char* label, const uint8_t* p, int n)
{
    printf("%s", label);
    for (int i = 0; i < n; i++) printf("%02x", p[i]);
    printf("\n");
}

int main()
{
    const char* msg = "the quick brown fox jumps over the lazy dog";
    const auto len = static_cast<uint64_t>(std::strlen(msg));

    FDCXHash::fdcxhash_context* ctx = FDCXHash::get_context(/*full=*/false); // light cache

    uint8_t out1[32], out2[32];
    FDCXHash::hash(out1, ctx, reinterpret_cast<const uint8_t*>(msg), len);
    FDCXHash::hash(out2, ctx, reinterpret_cast<const uint8_t*>(msg), len);

    // Known-answer: digest with the FDCX light-cache context.
    // Re-pin only if the seed/algorithm changes.
    const char* kExpected = "cf1263e09f9db74b3f11f908004106860ce4abfb0a9bdf740bb3f06177e454e9";
    char got[65];
    for (int i = 0; i < 32; i++) std::snprintf(got + i * 2, 3, "%02x", out1[i]);

    printf("input: \"%s\"\n", msg);
    print_hex("digest:      ", out1, 32);
    print_hex("digest (2nd):", out2, 32);

    const bool deterministic = std::memcmp(out1, out2, 32) == 0;
    const bool pinned = kExpected[0] != '\0';
    const bool matches = !pinned || std::strcmp(got, kExpected) == 0;
    printf("deterministic: %s\n", deterministic ? "yes" : "NO");
    printf("known-answer:  %s\n", !pinned ? "(unpinned - run and set kExpected)" : (matches ? "PASS" : "FAIL"));
    return (deterministic && matches) ? 0 : 1;
}
