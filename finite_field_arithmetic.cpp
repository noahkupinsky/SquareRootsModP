//
// Created by Noah Kupinsky on 7/17/25.
//

#include "finite_field_arithmetic.h"

using std::vector;

int mod_pow(int base, int exp, int p) {
    int result = 1;
    base = (p + (base % p)) % p;
    exp = ((p - 1) + (exp % (p - 1))) % (p - 1);
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % p;
        base = (base * base) % p;
        exp >>= 1;
    }
    return result;
}

inline int mod_mul(int a, int b, int p) {
    return ((a % p) * (b % p) % p);
}

int multiplicative_generator(const int p) {
    vector<int> factors;
    const int phi = p - 1;
    int n = phi;

    // factor phi (p-1)
    for (int i = 2; i*i <= n; ++i) {
        if (n % i == 0) {
            factors.push_back(i);
            while (n % i == 0)
                n /= i;
        }
    }
    if (n > 1)
        factors.push_back(n);

    for (int g = 2; g < p; ++g) {
        bool ok = true;
        for (const int factor : factors) {
            if (mod_pow(g, phi / factor, p) == 1) {
                ok = false;
                break;
            }
        }
        if (ok) return g;
    }

    return -1; // no prim root found
}

int primitive_nth_root(const int p, const int n) {
    return mod_pow(multiplicative_generator(p), (p - 1) / n, p);
}

std::pair<vector<vector<int>>, vector<vector<int>>> lagrange_matrices(const int p) {
    const int q = (p - 1) / 4;
    const int q_inv = mod_pow(q, -1, p);
    const int gamma = primitive_nth_root(p, 4 * q);
    const int zeta = mod_pow(gamma, 2, p);

    vector M0(q, vector<int>(q));
    vector M1(q, vector<int>(q));
    for (int n = 0; n < q; ++n) {
        for (int k = 0; k < q; ++k) {
            const int zeta_power = mod_pow(zeta, (2 * k - 1) * n, p);
            const int gamma_power = mod_pow(gamma, 1 - 2 * k, p);
            const int zeta_power_over_q =  mod_mul(zeta_power, q_inv, p);
            M0[n][q - 1 - k] = zeta_power_over_q;
            M1[n][q - 1 - k] = mod_mul(zeta_power_over_q, gamma_power, p);
        }
    }
    return std::make_pair(M0, M1);
}