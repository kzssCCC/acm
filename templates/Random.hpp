//author:kzssCCC

#pragma once

#include <bits/stdc++.h>

struct Random {
    using u64 = uint64_t;
    using u128 = __uint128_t;
    using i128 = __int128_t;
    using result_type = u64;

    std::mt19937_64 rng;

    Random(u64 seed = std::chrono::steady_clock::now().time_since_epoch().count())
        : rng(seed) {}

    static u64 mix(u64 x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    static constexpr u64 min() {
        return std::numeric_limits<u64>::min();
    }

    static constexpr u64 max() {
        return std::numeric_limits<u64>::max();
    }

    u64 operator()() {
        return mix(rng());
    }

    void seed(u64 x) {
        rng.seed(x);
    }

    template<class T = u64>
    T get() {
        if constexpr (std::is_floating_point_v<T>) {
            return get<T>(0, 1);
        } else {
            return get<T>(
                std::numeric_limits<T>::lowest(),
                std::numeric_limits<T>::max()
            );
        }
    }

    template<class T>
    T get(T l, T r) {
        assert(l <= r);

        if (l == r) return l;

        if constexpr (std::is_same_v<T, u128> ||
                      std::is_same_v<T, i128>) {

            u128 range = u128(r) - u128(l) + 1;

            if (range == 0)
                return T(raw128());

            u128 threshold = -range % range;
            u128 x;

            do {
                x = raw128();
            } while (x < threshold);

            return T(u128(l) + x % range);

        } else if constexpr (std::is_integral_v<T>) {

            using U = std::conditional_t<
                std::is_signed_v<T>, int64_t, uint64_t
            >;

            return T(std::uniform_int_distribution<U>(l, r)(*this));

        } else if constexpr (std::is_floating_point_v<T>) {

            return std::uniform_real_distribution<T>(l, r)(*this);

        } else {
            static_assert(std::is_arithmetic_v<T>, "Unsupported type");
        }
    }

private:
    u128 raw128() {
        u64 hi = (*this)();
        u64 lo = (*this)();
        return (u128(hi) << 64) | lo;
    }
};