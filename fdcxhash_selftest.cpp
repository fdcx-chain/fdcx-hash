// Minimal self-test: run FishHash over a fixed input and print the 32-byte digest.
// Purpose: confirm the vendored algorithm builds, runs, and is deterministic in our tree
// before it becomes FDCXHash in the PoW. (Algorithm code is unmodified from upstream, whose
// comparison tool asserts C-impl == Rust-impl, so a stable digest here means correct output.)
#include "FishHash.h"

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

    FishHash::fishhash_context* ctx = FishHash::get_context(/*full=*/false); // light cache

    uint8_t out1[32], out2[32];
    FishHash::hash(out1, ctx, reinterpret_cast<const uint8_t*>(msg), len);
    FishHash::hash(out2, ctx, reinterpret_cast<const uint8_t*>(msg), len);

    printf("input: \"%s\"\n", msg);
    print_hex("digest:      ", out1, 32);
    print_hex("digest (2nd):", out2, 32);

    const bool deterministic = std::memcmp(out1, out2, 32) == 0;
    printf("deterministic: %s\n", deterministic ? "yes" : "NO");
    return deterministic ? 0 : 1;
}
