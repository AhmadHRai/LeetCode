class Solution {
public:
    long long lcm(long long x, long long y) {
        return x / gcd(x, y) \* y;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(a, b);
        long long ac = lcm(a, c);
        long long bc = lcm(b, c);

        long long abc = lcm(ab, c);

        auto count = [&](long long mid) -> long long {
            return mid / a + mid / b + mid / c
            - mid / ab - mid / ac - mid / bc
            + mid / abc;
        };

        long long low = 1;
        long long high = 2e9;

        while (low < high) {
            long long mid = low + (high - low) / 2;

            if (count(mid) >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }

};

# another solution

class Solution {
public:
    long long lcm(long long x, long long y) {
        return x / gcd(x, y) \* y;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        using ll = long long;
        using i128 = __int128_t;

        ll ab = lcm(a, b);
        ll ac = lcm(a, c);
        ll bc = lcm(b, c);

        i128 abc = (i128)ab / gcd(ab, (ll)c) * c;

        auto count = [&](ll mid) -> ll {
            return mid / a + mid / b + mid / c
            - mid / ab - mid / ac - mid / bc
            + (ll)((i128)mid / abc);
        };

        ll low = 1, high = 2'000'000'000LL;

        while (low < high) {
            ll mid = low + (high - low) / 2;

            if (count(mid) >= n)
            high = mid;
            else
            low = mid + 1;
        }

        return (int)low;
    }

};
