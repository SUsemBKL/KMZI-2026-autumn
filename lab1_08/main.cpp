#include <cstdint>
#include <cstdio>
#include <cstring>
#include <array>

// ============================================================================
// 1. БелТ (СТБ 34.101.31), Вариант 8
// ============================================================================

class Belt {
public:
    explicit Belt(const uint8_t key[32]) {
        for (int i = 0; i < 8; ++i) {
            K_[i] = load32(key + 4 * i);
        }
    }

    void encryptBlock(const uint8_t in[16], uint8_t out[16]) const {
        uint32_t a = load32(in);
        uint32_t b = load32(in + 4);
        uint32_t c = load32(in + 8);
        uint32_t d = load32(in + 12);

        for (uint32_t r = 0; r < 8; ++r) {
            const int base = (7 * (int)r) & 7;
            const uint32_t k0 = K_[(base + 0) & 7];
            const uint32_t k1 = K_[(base + 1) & 7];
            const uint32_t k2 = K_[(base + 2) & 7];
            const uint32_t k3 = K_[(base + 3) & 7];
            const uint32_t k4 = K_[(base + 4) & 7];
            const uint32_t k5 = K_[(base + 5) & 7];
            const uint32_t k6 = K_[(base + 6) & 7];

            uint32_t e;
            b ^= G(a + k0, 5);
            c ^= G(d + k1, 21);
            a -= G(b + k2, 13);
            e = G(b + c + k3, 21) ^ (r + 1);
            b += e;
            c -= e;
            d += G(c + k4, 13);
            b ^= G(a + k5, 21);
            c ^= G(d + k6, 5);

            uint32_t t = a; a = b; b = t;
            t = c; c = d; d = t;
            t = b; b = c; c = t;
        }

        store32(out, b);
        store32(out + 4, d);
        store32(out + 8, a);
        store32(out + 12, c);
    }

private:
    uint32_t K_[8];

    static uint32_t load32(const uint8_t* p) {
        return static_cast<uint32_t>(p[0]) |
            (static_cast<uint32_t>(p[1]) << 8) |
            (static_cast<uint32_t>(p[2]) << 16) |
            (static_cast<uint32_t>(p[3]) << 24);
    }

    static void store32(uint8_t* p, uint32_t v) {
        p[0] = static_cast<uint8_t>(v);
        p[1] = static_cast<uint8_t>(v >> 8);
        p[2] = static_cast<uint8_t>(v >> 16);
        p[3] = static_cast<uint8_t>(v >> 24);
    }

    static uint32_t rotHi(uint32_t x, int r) {
        r &= 31;
        uint32_t mask = (uint32_t)(-(int32_t)(r != 0));
        uint32_t shift = (uint32_t)r;
        uint32_t res = (x << shift) | (x >> ((32 - shift) & 31));
        return (res & mask) | (x & ~mask);
    }

    static uint32_t G(uint32_t u, int r) {
        uint32_t t = static_cast<uint32_t>(H[u & 0xFFu]) |
            (static_cast<uint32_t>(H[(u >> 8) & 0xFFu]) << 8) |
            (static_cast<uint32_t>(H[(u >> 16) & 0xFFu]) << 16) |
            (static_cast<uint32_t>(H[(u >> 24) & 0xFFu]) << 24);
        return rotHi(t, r);
    }

    static constexpr std::array<uint8_t, 256> H = { {
        0xB1, 0x94, 0xBA, 0xC8, 0x0A, 0x08, 0xF5, 0x3B, 0x36, 0x6D, 0x00, 0x8E, 0x58, 0x4A, 0x5D, 0xE4,
        0x85, 0x04, 0xFA, 0x9D, 0x1B, 0xB6, 0xC7, 0xAC, 0x25, 0x2E, 0x72, 0xC2, 0x02, 0xFD, 0xCE, 0x0D,
        0x5B, 0xE3, 0xD6, 0x12, 0x17, 0xB9, 0x61, 0x81, 0xFE, 0x67, 0x86, 0xAD, 0x71, 0x6B, 0x89, 0x0B,
        0x5C, 0xB0, 0xC0, 0xFF, 0x33, 0xC3, 0x56, 0xB8, 0x35, 0xC4, 0x05, 0xAE, 0xD8, 0xE0, 0x7F, 0x99,
        0xE1, 0x2B, 0xDC, 0x1A, 0xE2, 0x82, 0x57, 0xEC, 0x70, 0x3F, 0xCC, 0xF0, 0x95, 0xEE, 0x8D, 0xF1,
        0xC1, 0xAB, 0x76, 0x38, 0x9F, 0xE6, 0x78, 0xCA, 0xF7, 0xC6, 0xF8, 0x60, 0xD5, 0xBB, 0x9C, 0x4F,
        0xF3, 0x3C, 0x65, 0x7B, 0x63, 0x7C, 0x30, 0x6A, 0xDD, 0x4E, 0xA7, 0x79, 0x9E, 0xB2, 0x3D, 0x31,
        0x3E, 0x98, 0xB5, 0x6E, 0x27, 0xD3, 0xBC, 0xCF, 0x59, 0x1E, 0x18, 0x1F, 0x4C, 0x5A, 0xB7, 0x93,
        0xE9, 0xDE, 0xE7, 0x2C, 0x8F, 0x0C, 0x0F, 0xA6, 0x2D, 0xDB, 0x49, 0xF4, 0x6F, 0x73, 0x96, 0x47,
        0x06, 0x07, 0x53, 0x16, 0xED, 0x24, 0x7A, 0x37, 0x39, 0xCB, 0xA3, 0x83, 0x03, 0xA9, 0x8B, 0xF6,
        0x92, 0xBD, 0x9B, 0x1C, 0xE5, 0xD1, 0x41, 0x01, 0x54, 0x45, 0xFB, 0xC9, 0x5E, 0x4D, 0x0E, 0xF2,
        0x68, 0x20, 0x80, 0xAA, 0x22, 0x7D, 0x64, 0x2F, 0x26, 0x87, 0xF9, 0x34, 0x90, 0x40, 0x55, 0x11,
        0xBE, 0x32, 0x97, 0x13, 0x43, 0xFC, 0x9A, 0x48, 0xA0, 0x2A, 0x88, 0x5F, 0x19, 0x4B, 0x09, 0xA1,
        0x7E, 0xCD, 0xA4, 0xD0, 0x15, 0x44, 0xAF, 0x8C, 0xA5, 0x84, 0x50, 0xBF, 0x66, 0xD2, 0xE8, 0x8A,
        0xA2, 0xD7, 0x46, 0x52, 0x42, 0xA8, 0xDF, 0xB3, 0x69, 0x74, 0xC5, 0x51, 0xEB, 0x23, 0x29, 0x21,
        0xD4, 0xEF, 0xD9, 0xB4, 0x3A, 0x62, 0x28, 0x75, 0x91, 0x14, 0x10, 0xEA, 0x77, 0x6C, 0xDA, 0x1D
    } };
};

// ============================================================================
// 2. Galois Field (0x1C3)
// ============================================================================

class GaloisField {
public:
    static uint8_t add(uint8_t a, uint8_t b) { return a ^ b; }

    static uint8_t multiply(uint8_t a, uint8_t b, uint16_t poly) {
        uint16_t res = 0, aa = a;
        for (int i = 0; i < 8; ++i) {
            uint16_t mask = -(uint16_t)((b >> i) & 1);
            res ^= (aa & mask);
            aa <<= 1;
            uint16_t high = aa & 0x100;
            aa ^= (high ? poly : 0);
        }
        return (uint8_t)res;
    }

    static uint8_t multiply_ct(uint8_t a, uint8_t b, uint16_t poly) {
        uint16_t res = 0, aa = a;
        for (int i = 0; i < 8; ++i) {
            uint16_t mask = -(uint16_t)((b >> i) & 1);
            res ^= (aa & mask);
            aa <<= 1;
            uint16_t high = aa & 0x100;
            uint16_t red_mask = -(high >> 8);
            aa ^= (poly & red_mask);
        }
        return (uint8_t)res;
    }

    static uint8_t inverse(uint8_t a, uint16_t poly) {
        uint8_t x1 = a;
        uint8_t x2 = multiply_ct(x1, x1, poly);
        uint8_t x4 = multiply_ct(x2, x2, poly);
        uint8_t x8 = multiply_ct(x4, x4, poly);
        uint8_t x16 = multiply_ct(x8, x8, poly);
        uint8_t x32 = multiply_ct(x16, x16, poly);
        uint8_t x64 = multiply_ct(x32, x32, poly);
        uint8_t x128 = multiply_ct(x64, x64, poly);

        uint8_t res = multiply_ct(x2, x4, poly);
        res = multiply_ct(res, x8, poly);
        res = multiply_ct(res, x16, poly);
        res = multiply_ct(res, x32, poly);
        res = multiply_ct(res, x64, poly);
        res = multiply_ct(res, x128, poly);
        return res;
    }

    static std::array<uint8_t, 256> generateSBox(uint16_t poly) {
        std::array<uint8_t, 256> sbox{};
        for (int i = 0; i < 256; ++i) {
            uint8_t inv = inverse((uint8_t)i, poly);
            uint8_t s = inv;
            s ^= (uint8_t)((inv << 1) | (inv >> 7));
            s ^= (uint8_t)((inv << 2) | (inv >> 6));
            s ^= (uint8_t)((inv << 3) | (inv >> 5));
            s ^= (uint8_t)((inv << 4) | (inv >> 4));
            s ^= 0x63;
            sbox[i] = s;
        }
        return sbox;
    }
};

// ============================================================================
// 3. AEAD-GCM
// ============================================================================

class GCM {
public:
    explicit GCM(const Belt& cipher) : cipher_(cipher) {
        uint8_t zero[16] = { 0 };
        cipher_.encryptBlock(zero, H_);
    }

    static void gf128Mul(const uint8_t a[16], const uint8_t b[16], uint8_t out[16]) {
        uint8_t z[16] = { 0 };
        uint8_t v[16];
        std::memcpy(v, b, 16);
        for (int i = 0; i < 128; ++i) {
            uint8_t bit = (a[i / 8] >> (7 - (i % 8))) & 1;
            uint8_t mask = (uint8_t)(-bit);
            for (int j = 0; j < 16; ++j) z[j] ^= (v[j] & mask);
            uint8_t lsb = v[15] & 1;
            uint8_t carry = 0;
            for (int j = 0; j < 16; ++j) {
                uint8_t next = (v[j] >> 1) | (carry << 7);
                carry = v[j] & 1;
                v[j] = next;
            }
            uint8_t red = (uint8_t)(-lsb);
            v[0] ^= (0xE1 & red);
        }
        std::memcpy(out, z, 16);
    }

    void ghash(const uint8_t* aad, size_t aadLen,
        const uint8_t* ct, size_t ctLen,
        uint8_t out[16]) const {
        uint8_t y[16] = { 0 };
        uint8_t block[16] = { 0 };

        size_t i = 0;
        while (i < aadLen) {
            size_t n = (aadLen - i >= 16) ? 16 : (aadLen - i);
            std::memset(block, 0, 16);
            std::memcpy(block, aad + i, n);
            for (int j = 0; j < 16; ++j) y[j] ^= block[j];
            gf128Mul(y, H_, y);
            i += n;
        }

        i = 0;
        while (i < ctLen) {
            size_t n = (ctLen - i >= 16) ? 16 : (ctLen - i);
            std::memset(block, 0, 16);
            std::memcpy(block, ct + i, n);
            for (int j = 0; j < 16; ++j) y[j] ^= block[j];
            gf128Mul(y, H_, y);
            i += n;
        }

        std::memset(block, 0, 16);
        uint64_t aadBits = (uint64_t)aadLen * 8;
        uint64_t ctBits = (uint64_t)ctLen * 8;
        for (int j = 0; j < 8; ++j) {
            block[j] = (uint8_t)(aadBits >> (56 - 8 * j));
            block[8 + j] = (uint8_t)(ctBits >> (56 - 8 * j));
        }
        for (int j = 0; j < 16; ++j) y[j] ^= block[j];
        gf128Mul(y, H_, y);
        std::memcpy(out, y, 16);
    }

    void encryptAEAD(const uint8_t iv[12],
        const uint8_t* aad, size_t aadLen,
        const uint8_t* pt, size_t ptLen,
        uint8_t* ct, uint8_t tag[16]) const {
        uint8_t cb[16];
        std::memcpy(cb, iv, 12);
        cb[12] = 0; cb[13] = 0; cb[14] = 0; cb[15] = 1;

        uint32_t ctr = 2;
        size_t off = 0;
        while (off < ptLen) {
            uint8_t ks[16];
            cb[12] = (uint8_t)(ctr >> 24);
            cb[13] = (uint8_t)(ctr >> 16);
            cb[14] = (uint8_t)(ctr >> 8);
            cb[15] = (uint8_t)(ctr);
            cipher_.encryptBlock(cb, ks);
            size_t n = (ptLen - off >= 16) ? 16 : (ptLen - off);
            for (size_t j = 0; j < n; ++j) ct[off + j] = pt[off + j] ^ ks[j];
            off += n;
            ++ctr;
        }

        uint8_t gh[16];
        ghash(aad, aadLen, ct, ptLen, gh);

        uint8_t ej0[16];
        std::memcpy(cb, iv, 12);
        cb[12] = 0; cb[13] = 0; cb[14] = 0; cb[15] = 1;
        cipher_.encryptBlock(cb, ej0);

        for (int j = 0; j < 16; ++j) tag[j] = ej0[j] ^ gh[j];
    }

    static bool constantTimeCompare(const uint8_t a[16], const uint8_t b[16]) {
        uint8_t diff = 0;
        for (int i = 0; i < 16; ++i) diff |= (uint8_t)(a[i] ^ b[i]);
        return diff == 0;
    }

private:
    const Belt& cipher_;
    uint8_t H_[16];
};

// ============================================================================
// 4. Тесты
// ============================================================================

static int failed = 0;

static void check(const char* name, bool ok) {
    std::printf("[%s] %s\n", ok ? "OK  " : "FAIL", name);
    if (!ok) ++failed;
}

static void testGalois() {
    const uint16_t P_X = 0x1C3;
    std::printf("Info: 0x57 * 0x83 mod 0x1C3 = 0x%02X\n",
        GaloisField::multiply(0x57, 0x83, P_X));

    check("inverse(0x00) == 0x00", GaloisField::inverse(0x00, P_X) == 0x00);

    bool invOk = true;
    for (int a = 1; a < 256; ++a) {
        uint8_t inv = GaloisField::inverse((uint8_t)a, P_X);
        if (GaloisField::multiply_ct((uint8_t)a, inv, P_X) != 0x01) {
            invOk = false;
            std::printf("  inverse fail at a=0x%02X\n", a);
            break;
        }
    }
    check("multiply(a, inverse(a)) == 1 for all a in 1..255 (0x1C3)", invOk);

    bool reducibleFails = false;
    for (int a = 1; a < 256; ++a) {
        uint8_t inv = GaloisField::inverse((uint8_t)a, 0x100);
        if (GaloisField::multiply_ct((uint8_t)a, inv, 0x100) != 0x01) {
            reducibleFails = true;
            break;
        }
    }
    check("reducible polynomial 0x100 fails inverse check", reducibleFails);

    bool match = true;
    for (int a = 0; a < 256; ++a) {
        for (int b = 0; b < 256; ++b) {
            uint8_t fast = GaloisField::multiply_ct((uint8_t)a, (uint8_t)b, P_X);
            uint16_t acc = 0;
            uint16_t aa = (uint16_t)a;
            for (int i = 0; i < 8; ++i) {
                if ((b >> i) & 1) acc ^= (aa << i);
            }
            for (int bit = 14; bit >= 8; --bit) {
                if ((acc >> bit) & 1) acc ^= (P_X << (bit - 8));
            }
            if (fast != (uint8_t)acc) match = false;
        }
    }
    check("Constant-time mult matches all 256x256 reference values for 0x1C3", match);

    auto aesSbox = GaloisField::generateSBox(0x11B);
    check("AES S-box[0x00] == 0x63", aesSbox[0x00] == 0x63);
    check("AES S-box[0x01] == 0x7C", aesSbox[0x01] == 0x7C);
}

static void testBeltAndGCM() {
    const uint8_t key[32] = {
        0xE9, 0xDE, 0xE7, 0x2C, 0x8F, 0x0C, 0x0F, 0xA6, 0x2D, 0xDB, 0x49, 0xF4, 0x6F, 0x73, 0x96, 0x47,
        0x06, 0x07, 0x53, 0x16, 0xED, 0x24, 0x7A, 0x37, 0x39, 0xCB, 0xA3, 0x83, 0x03, 0xA9, 0x8B, 0xF6
    };
    const uint8_t x[16] = {
        0xB1, 0x94, 0xBA, 0xC8, 0x0A, 0x08, 0xF5, 0x3B, 0x36, 0x6D, 0x00, 0x8E, 0x58, 0x4A, 0x5D, 0xE4
    };

    Belt belt(key);
    uint8_t y[16];
    belt.encryptBlock(x, y);

    std::printf("Belt output: ");
    for (int i = 0; i < 16; ++i) std::printf("%02X", y[i]);
    std::printf("\n");

    const uint8_t expected[16] = {
        0x69, 0xCC, 0xA1, 0xC9, 0x35, 0x57, 0xC9, 0xE3, 0xD6, 0x6B, 0xC3, 0xE0, 0xFA, 0x88, 0xFA, 0x6E
    };
    check("Belt block test vector", std::memcmp(y, expected, 16) == 0);

    GCM gcm(belt);
    uint8_t iv[12] = { 0 };
    uint8_t aad[8] = { 1,2,3,4,5,6,7,8 };
    uint8_t pt[20] = { 0 };
    uint8_t ct[20], tag[16];
    gcm.encryptAEAD(iv, aad, sizeof(aad), pt, sizeof(pt), ct, tag);

    uint8_t tag2[16];
    gcm.encryptAEAD(iv, aad, sizeof(aad), pt, sizeof(pt), ct, tag2);
    check("GCM tag deterministic", GCM::constantTimeCompare(tag, tag2));

    tag2[0] ^= 1;
    check("GCM constant-time compare detects diff", !GCM::constantTimeCompare(tag, tag2));
}

int main() {
    std::printf("=== Variant 8: Belt + Galois(0x1C3) + Constant-time Key Expansion ===\n\n");

    testGalois();
    std::printf("\n");
    testBeltAndGCM();

    std::printf("\n%s\n", failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED");
    return failed == 0 ? 0 : 1;
}