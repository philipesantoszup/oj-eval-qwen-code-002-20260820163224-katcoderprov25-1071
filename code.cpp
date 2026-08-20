#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

// Integer 1:
// Implement a signed big integer class that only needs to support simple addition and subtraction

// Integer 2:
// Implement a signed big integer class that supports addition, subtraction, multiplication, and division, and overload related operators

// Do not use any header files other than the following
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

// Do not use "using namespace std;"

namespace sjtu {
class int2048 {
  // todo
public:
  // Constructors
  int2048();
  int2048(long long);
  int2048(const std::string &);
  int2048(const int2048 &);

  // The parameter types of the following functions are for reference only, you can choose to use constant references or not
  // If needed, you can add other required functions yourself
  // ===================================
  // Integer1
  // ===================================

  // Read a big integer
  void read(const std::string &);
  // Output the stored big integer, no need for newline
  void print();

  // Add a big integer
  int2048 &add(const int2048 &);
  // Return the sum of two big integers
  friend int2048 add(int2048, const int2048 &);

  // Subtract a big integer
  int2048 &minus(const int2048 &);
  // Return the difference of two big integers
  friend int2048 minus(int2048, const int2048 &);

  // ===================================
  // Integer2
  // ===================================

  int2048 operator+() const;
  int2048 operator-() const;

  int2048 &operator=(const int2048 &);

  int2048 &operator+=(const int2048 &);
  friend int2048 operator+(int2048, const int2048 &);

  int2048 &operator-=(const int2048 &);
  friend int2048 operator-(int2048, const int2048 &);

  int2048 &operator*=(const int2048 &);
  friend int2048 operator*(int2048, const int2048 &);

  int2048 &operator/=(const int2048 &);
  friend int2048 operator/(int2048, const int2048 &);

  int2048 &operator%=(const int2048 &);
  friend int2048 operator%(int2048, const int2048 &);

  friend std::istream &operator>>(std::istream &, int2048 &);
  friend std::ostream &operator<<(std::ostream &, const int2048 &);

  friend bool operator==(const int2048 &, const int2048 &);
  friend bool operator!=(const int2048 &, const int2048 &);
  friend bool operator<(const int2048 &, const int2048 &);
  friend bool operator>(const int2048 &, const int2048 &);
  friend bool operator<=(const int2048 &, const int2048 &);
  friend bool operator>=(const int2048 &, const int2048 &);

private:
  static const int BASE = 1000000000;
  static const int BASE_DIGITS = 9;
  bool sign;
  std::vector<int> digits;  // little-endian, each element in [0, BASE)

  void trim();
  void negate();
  int compareAbs(const int2048 &) const;  // -1, 0, 1
  void multiplyByInt(int v);  // v in [0, BASE)
  int divideByInt(int v);     // v in [1, BASE), returns remainder

  // For Karatsuba multiplication
  static void karatsuba(const std::vector<int>& a, const std::vector<int>& b, std::vector<int>& result);
  static void multiplyHigh(const std::vector<int>& a, const std::vector<int>& b, std::vector<int>& result);

  // For division
  static void divmod(const int2048& a, const int2048& b, int2048& q, int2048& r);
};
} // namespace sjtu

#endif

namespace sjtu {

// ========== Private helpers ==========

void int2048::trim() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    if (digits.size() == 1 && digits[0] == 0) {
        sign = true;
    }
}

void int2048::negate() {
    if (digits.size() == 1 && digits[0] == 0) return;
    sign = !sign;
}

// Returns -1 if |this| < |other|, 0 if equal, 1 if |this| > |other|
int int2048::compareAbs(const int2048 &other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() < other.digits.size() ? -1 : 1;
    }
    for (int i = (int)digits.size() - 1; i >= 0; i--) {
        if (digits[i] != other.digits[i]) {
            return digits[i] < other.digits[i] ? -1 : 1;
        }
    }
    return 0;
}

// Multiply by a single int v where 0 <= v < BASE
void int2048::multiplyByInt(int v) {
    if (v == 0) {
        digits = {0};
        sign = true;
        return;
    }
    if (v == 1) return;
    long long carry = 0;
    for (size_t i = 0; i < digits.size(); i++) {
        long long cur = (long long)digits[i] * v + carry;
        digits[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    while (carry) {
        digits.push_back((int)(carry % BASE));
        carry /= BASE;
    }
}

// Divide by a single int v where 1 <= v < BASE, returns remainder
int int2048::divideByInt(int v) {
    long long remainder = 0;
    for (int i = (int)digits.size() - 1; i >= 0; i--) {
        long long cur = digits[i] + remainder * BASE;
        digits[i] = (int)(cur / v);
        remainder = cur % v;
    }
    trim();
    return (int)remainder;
}

static const int KBASE = 1000000000;

// Compare two magnitude vectors: returns -1, 0, 1
static int compareVec(const std::vector<int>& a, const std::vector<int>& b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    for (int i = (int)a.size() - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

// Subtract: a = a - b, assumes a >= b
static void subVec(std::vector<int>& a, const std::vector<int>& b) {
    long long borrow = 0;
    for (size_t i = 0; i < a.size(); i++) {
        long long sub = (i < b.size() ? b[i] : 0) + borrow;
        if (a[i] < (int)(sub % KBASE)) {
            a[i] += KBASE - (int)(sub % KBASE);
            borrow = sub / KBASE + 1;
        } else {
            a[i] -= (int)(sub % KBASE);
            borrow = sub / KBASE;
        }
    }
    while (a.size() > 1 && a.back() == 0) a.pop_back();
}

// Multiply a by v and add to result starting at offset
static void mulAddVec(std::vector<int>& result, const std::vector<int>& a, int v, size_t offset) {
    if (v == 0) return;
    long long carry = 0;
    for (size_t i = 0; i < a.size(); i++) {
        size_t idx = i + offset;
        long long cur = result[idx] + (long long)a[i] * v + carry;
        result[idx] = (int)(cur % KBASE);
        carry = cur / KBASE;
    }
    size_t idx = a.size() + offset;
    while (carry) {
        if (idx >= result.size()) result.push_back(0);
        long long cur = result[idx] + carry;
        result[idx] = (int)(cur % KBASE);
        carry = cur / KBASE;
        idx++;
    }
}

// Karatsuba multiplication for large numbers
void int2048::karatsuba(const std::vector<int>& a, const std::vector<int>& b, std::vector<int>& result) {
    int n = (int)a.size();
    int m = (int)b.size();
    
    // Use schoolbook for small sizes
    if (n <= 48 || m <= 48) {
        result.assign(n + m, 0);
        for (int i = 0; i < n; i++) {
            long long carry = 0;
            for (int j = 0; j < m; j++) {
                long long cur = result[i + j] + (long long)a[i] * b[j] + carry;
                result[i + j] = (int)(cur % BASE);
                carry = cur / BASE;
            }
            if (carry) result[i + m] += (int)carry;
        }
        long long carry = 0;
        for (size_t i = 0; i < result.size(); i++) {
            long long cur = result[i] + carry;
            result[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry) {
            result.push_back((int)(carry % BASE));
            carry /= BASE;
        }
        while (result.size() > 1 && result.back() == 0) result.pop_back();
        return;
    }
    
    int k = (n < m ? n : m) / 2;
    
    std::vector<int> a_low(a.begin(), a.begin() + std::min(k, (int)a.size()));
    std::vector<int> a_high;
    if (k < (int)a.size()) a_high.assign(a.begin() + k, a.end());
    else a_high = {0};
    
    std::vector<int> b_low(b.begin(), b.begin() + std::min(k, (int)b.size()));
    std::vector<int> b_high;
    if (k < (int)b.size()) b_high.assign(b.begin() + k, b.end());
    else b_high = {0};
    
    std::vector<int> z0, z1, z2;
    karatsuba(a_low, b_low, z0);
    karatsuba(a_high, b_high, z2);
    
    // a_sum = a_low + a_high
    std::vector<int> a_sum = a_low;
    long long c = 0;
    for (size_t i = 0; i < a_high.size(); i++) {
        if (i < a_sum.size()) c += (long long)a_sum[i] + a_high[i];
        else c += (long long)a_high[i];
        if (i < a_sum.size()) { a_sum[i] = (int)(c % BASE); c /= BASE; }
        else { a_sum.push_back((int)(c % BASE)); c /= BASE; }
    }
    while (c) { a_sum.push_back((int)c); c = 0; }
    
    // b_sum = b_low + b_high
    std::vector<int> b_sum = b_low;
    c = 0;
    for (size_t i = 0; i < b_high.size(); i++) {
        if (i < b_sum.size()) c += (long long)b_sum[i] + b_high[i];
        else c += (long long)b_high[i];
        if (i < b_sum.size()) { b_sum[i] = (int)(c % BASE); c /= BASE; }
        else { b_sum.push_back((int)(c % BASE)); c /= BASE; }
    }
    while (c) { b_sum.push_back((int)c); c = 0; }
    
    karatsuba(a_sum, b_sum, z1);
    
    // z1 = z1 - z0 - z2
    long long borrow = 0;
    for (size_t i = 0; i < z1.size(); i++) {
        long long sub = (i < z0.size() ? z0[i] : 0) + borrow;
        long long cur = (long long)z1[i] - sub;
        if (cur < 0) { cur += BASE; borrow = 1; } else borrow = 0;
        z1[i] = (int)cur;
    }
    borrow = 0;
    for (size_t i = 0; i < z1.size(); i++) {
        long long sub = (i < z2.size() ? z2[i] : 0) + borrow;
        long long cur = (long long)z1[i] - sub;
        if (cur < 0) { cur += BASE; borrow = 1; } else borrow = 0;
        z1[i] = (int)cur;
    }
    
    // result = z2 * x^(2k) + z1 * x^k + z0
    int total_size = std::max((int)z0.size(), std::max((int)z1.size() + k, (int)z2.size() + 2 * k));
    result.assign(total_size, 0);
    for (size_t i = 0; i < z0.size(); i++) result[i] += z0[i];
    for (size_t i = 0; i < z1.size(); i++) result[i + k] += z1[i];
    for (size_t i = 0; i < z2.size(); i++) result[i + 2 * k] += z2[i];
    
    long long carry = 0;
    for (size_t i = 0; i < result.size(); i++) {
        long long cur = result[i] + carry;
        result[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    while (carry) {
        result.push_back((int)(carry % BASE));
        carry /= BASE;
    }
    while (result.size() > 1 && result.back() == 0) result.pop_back();
}

void int2048::multiplyHigh(const std::vector<int>& a, const std::vector<int>& b, std::vector<int>& result) {
    karatsuba(a, b, result);
}

// a and b are positive (abs values), computes q = a/b, r = a%b
void int2048::divmod(const int2048& a, const int2048& b, int2048& q, int2048& r) {
    if (a.digits.size() == 1 && a.digits[0] == 0) {
        q = int2048(0);
        r = int2048(0);
        return;
    }

    int cmp = a.compareAbs(b);
    if (cmp < 0) {
        q = int2048(0);
        r = a;
        return;
    }
    if (cmp == 0) {
        q = int2048(1);
        r = int2048(0);
        return;
    }

    // Knuth's Algorithm D
    // Normalize: multiply so that divisor's leading digit >= BASE/2
    int divisor_lead = b.digits.back();
    int factor = BASE / (divisor_lead + 1) + 1;

    std::vector<int> dv = b.digits;
    long long carry = 0;
    for (size_t i = 0; i < dv.size(); i++) {
        long long cur = (long long)dv[i] * factor + carry;
        dv[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    if (carry) dv.push_back((int)carry);

    std::vector<int> rv = a.digits;
    carry = 0;
    for (size_t i = 0; i < rv.size(); i++) {
        long long cur = (long long)rv[i] * factor + carry;
        rv[i] = (int)(cur % BASE);
        carry = cur / BASE;
    }
    if (carry) rv.push_back((int)carry);

    int n = (int)dv.size();
    int m = (int)rv.size() - n;
    // rv should have m+n+1 digits for the algorithm; pad with leading zero if needed
    if ((int)rv.size() < n + m + 1) rv.push_back(0);

    std::vector<int> qv(m + 1, 0);

    for (int j = m; j >= 0; j--) {
        // Estimate quotient digit
        long long x = rv[j + n];
        long long y = rv[j + n - 1];
        long long guess = (x * BASE + y) / dv[n - 1];
        if (guess >= BASE) guess = BASE - 1;

        // Check and correct
        while (guess > 0) {
            // Check if guess * dv > rv[j..j+n]
            bool too_big = false;
            if (guess * dv[n - 2] > ((rv[j + n] * BASE + rv[j + n - 1] - guess * dv[n - 1]) * BASE + rv[j + n - 2])) {
                guess--;
                continue;
            }

            // Verify with full multiplication
            long long pc = 0;
            too_big = false;
            for (int k = 0; k < n; k++) {
                int idx = j + k;
                long long prod = guess * (long long)dv[k] + pc;
                int prod_digit = (int)(prod % BASE);
                pc = prod / BASE;
                if (idx >= (int)rv.size()) {
                    if (prod_digit != 0) { too_big = true; break; }
                } else {
                    if (prod_digit > rv[idx]) { too_big = true; break; }
                    if (prod_digit < rv[idx]) { pc = -1; break; }
                }
            }
            if (too_big) { guess--; continue; }
            break;
        }

        qv[j] = (int)guess;

        // Subtract guess * dv from rv[j..j+n]
        if (guess > 0) {
            long long bor = 0;
            for (int k = 0; k < n; k++) {
                int idx = j + k;
                long long sub = guess * (long long)dv[k] + bor;
                int sub_digit = (int)(sub % BASE);
                bor = sub / BASE;
                long long cur2 = rv[idx] - sub_digit;
                if (cur2 < 0) { cur2 += BASE; bor++; }
                rv[idx] = (int)cur2;
            }
            // Propagate borrow
            int idx2 = j + n;
            while (bor > 0 && idx2 < (int)rv.size()) {
                if (rv[idx2] < (int)(bor % BASE)) {
                    rv[idx2] += BASE - (int)(bor % BASE);
                    bor = bor / BASE + 1;
                } else {
                    rv[idx2] -= (int)(bor % BASE);
                    bor /= BASE;
                    break;
                }
                idx2++;
            }
            // If borrow went too far, correct
            if (bor != 0) {
                // guess was too big by 1
                qv[j]--;
                long long c2 = 0;
                for (int k = 0; k < n; k++) {
                    int idx = j + k;
                    long long cur3 = rv[idx] + dv[k] + c2;
                    rv[idx] = (int)(cur3 % BASE);
                    c2 = cur3 / BASE;
                }
            }
        }
    }

    q.digits = qv;
    q.sign = true;
    q.trim();

    // r = rv[0..n-1] / factor
    r.digits.assign(rv.begin(), rv.begin() + n);
    r.sign = true;
    r.divideByInt(factor);
    r.trim();
}

// ========== Constructors ==========

int2048::int2048() : sign(true), digits{0} {}

int2048::int2048(long long v) : sign(true) {
    if (v < 0) {
        sign = false;
        v = -v;
    }
    if (v == 0) {
        digits = {0};
    } else {
        while (v > 0) {
            digits.push_back((int)(v % BASE));
            v /= BASE;
        }
    }
}

int2048::int2048(const std::string &s) : sign(true), digits{0} {
    read(s);
}

int2048::int2048(const int2048 &other) : sign(other.sign), digits(other.digits) {}

// ========== read / print ==========

void int2048::read(const std::string &s) {
    sign = true;
    digits.clear();
    
    size_t start = 0;
    if (!s.empty() && s[0] == '-') {
        sign = false;
        start = 1;
    } else if (!s.empty() && s[0] == '+') {
        start = 1;
    }
    
    while (start < s.size() && s[start] == '0') start++;
    
    if (start >= s.size()) {
        digits = {0};
        sign = true;
        return;
    }
    
    std::string num = s.substr(start);
    int len = (int)num.size();
    // Parse from right to left in chunks of BASE_DIGITS (little-endian)
    for (int i = len; i > 0; i -= BASE_DIGITS) {
        int chunk_start = std::max(0, i - BASE_DIGITS);
        int chunk_len = i - chunk_start;
        digits.push_back(std::stoi(num.substr(chunk_start, chunk_len)));
    }
    if (digits.empty()) {
        digits = {0};
        sign = true;
    }
}

void int2048::print() {
    if (!sign) std::cout << '-';
    if (digits.empty()) { std::cout << '0'; return; }
    std::printf("%d", digits.back());
    for (int i = (int)digits.size() - 2; i >= 0; i--) {
        std::printf("%09d", digits[i]);
    }
}

// ========== Basic operations ==========

int2048 &int2048::add(const int2048 &other) {
    if (sign == other.sign) {
        long long carry = 0;
        size_t n = std::max(digits.size(), other.digits.size());
        digits.resize(n, 0);
        for (size_t i = 0; i < n; i++) {
            long long cur = digits[i] + (i < other.digits.size() ? other.digits[i] : 0) + carry;
            digits[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        if (carry) digits.push_back((int)carry);
    } else {
        int cmp = compareAbs(other);
        if (cmp == 0) {
            digits = {0};
            sign = true;
            return *this;
        }
        if (cmp > 0) {
            long long borrow = 0;
            for (size_t i = 0; i < digits.size(); i++) {
                long long sub = (i < other.digits.size() ? other.digits[i] : 0) + borrow;
                if (digits[i] < (int)(sub % BASE)) {
                    digits[i] += BASE - (int)(sub % BASE);
                    borrow = sub / BASE + 1;
                } else {
                    digits[i] -= (int)(sub % BASE);
                    borrow = sub / BASE;
                }
            }
        } else {
            std::vector<int> new_digits = other.digits;
            long long borrow = 0;
            for (size_t i = 0; i < new_digits.size(); i++) {
                long long sub = (i < digits.size() ? digits[i] : 0) + borrow;
                if (new_digits[i] < (int)(sub % BASE)) {
                    new_digits[i] += BASE - (int)(sub % BASE);
                    borrow = sub / BASE + 1;
                } else {
                    new_digits[i] -= (int)(sub % BASE);
                    borrow = sub / BASE;
                }
            }
            digits = new_digits;
            sign = !sign;
        }
        trim();
    }
    return *this;
}

int2048 add(int2048 a, const int2048 &b) {
    a.add(b);
    return a;
}

int2048 &int2048::minus(const int2048 &other) {
    if (sign != other.sign) {
        long long carry = 0;
        size_t n = std::max(digits.size(), other.digits.size());
        digits.resize(n, 0);
        for (size_t i = 0; i < n; i++) {
            long long cur = digits[i] + (i < other.digits.size() ? other.digits[i] : 0) + carry;
            digits[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        if (carry) digits.push_back((int)carry);
    } else {
        int cmp = compareAbs(other);
        if (cmp == 0) {
            digits = {0};
            sign = true;
            return *this;
        }
        if (cmp > 0) {
            long long borrow = 0;
            for (size_t i = 0; i < digits.size(); i++) {
                long long sub = (i < other.digits.size() ? other.digits[i] : 0) + borrow;
                if (digits[i] < (int)(sub % BASE)) {
                    digits[i] += BASE - (int)(sub % BASE);
                    borrow = sub / BASE + 1;
                } else {
                    digits[i] -= (int)(sub % BASE);
                    borrow = sub / BASE;
                }
            }
        } else {
            std::vector<int> new_digits = other.digits;
            long long borrow = 0;
            for (size_t i = 0; i < new_digits.size(); i++) {
                long long sub = (i < digits.size() ? digits[i] : 0) + borrow;
                if (new_digits[i] < (int)(sub % BASE)) {
                    new_digits[i] += BASE - (int)(sub % BASE);
                    borrow = sub / BASE + 1;
                } else {
                    new_digits[i] -= (int)(sub % BASE);
                    borrow = sub / BASE;
                }
            }
            digits = new_digits;
            sign = !sign;
        }
        trim();
    }
    return *this;
}

int2048 minus(int2048 a, const int2048 &b) {
    a.minus(b);
    return a;
}

// ========== Operator overloading ==========

int2048 int2048::operator+() const { return *this; }

int2048 int2048::operator-() const {
    int2048 result = *this;
    result.negate();
    return result;
}

int2048 &int2048::operator=(const int2048 &other) {
    if (this != &other) {
        sign = other.sign;
        digits = other.digits;
    }
    return *this;
}

int2048 &int2048::operator+=(const int2048 &other) { return add(other); }

int2048 operator+(int2048 a, const int2048 &b) { return a.add(b), a; }

int2048 &int2048::operator-=(const int2048 &other) { return minus(other); }

int2048 operator-(int2048 a, const int2048 &b) { return a.minus(b), a; }

int2048 &int2048::operator*=(const int2048 &other) {
    if ((digits.size() == 1 && digits[0] == 0) ||
        (other.digits.size() == 1 && other.digits[0] == 0)) {
        digits = {0};
        sign = true;
        return *this;
    }
    
    sign = (sign == other.sign);
    
    if (digits.size() > 64 && other.digits.size() > 64) {
        std::vector<int> result;
        karatsuba(digits, other.digits, result);
        digits = result;
    } else {
        std::vector<int> result(digits.size() + other.digits.size(), 0);
        for (size_t i = 0; i < digits.size(); i++) {
            long long carry = 0;
            for (size_t j = 0; j < other.digits.size(); j++) {
                long long cur = result[i + j] + (long long)digits[i] * other.digits[j] + carry;
                result[i + j] = (int)(cur % BASE);
                carry = cur / BASE;
            }
            if (carry) result[i + other.digits.size()] += (int)carry;
        }
        long long carry = 0;
        for (size_t i = 0; i < result.size(); i++) {
            long long cur = result[i] + carry;
            result[i] = (int)(cur % BASE);
            carry = cur / BASE;
        }
        while (carry) {
            result.push_back((int)(carry % BASE));
            carry /= BASE;
        }
        digits = result;
    }
    
    trim();
    return *this;
}

int2048 operator*(int2048 a, const int2048 &b) { return a *= b, a; }

int2048 &int2048::operator/=(const int2048 &other) {
    int2048 abs_this = *this;
    int2048 abs_other = other;
    abs_this.sign = true;
    abs_other.sign = true;
    
    int2048 q, r;
    divmod(abs_this, abs_other, q, r);
    
    bool q_neg = (sign != other.sign);
    bool remainder_nonzero = !(r.digits.size() == 1 && r.digits[0] == 0);
    
    // Floor division: round toward -inf
    if (q_neg && remainder_nonzero) {
        q.add(int2048(1));
        q.sign = false;
    } else if (q_neg) {
        q.sign = false;
    } else {
        q.sign = true;
    }
    
    // Ensure zero is always positive
    if (q.digits.size() == 1 && q.digits[0] == 0) {
        q.sign = true;
    }
    
    *this = q;
    return *this;
}

int2048 operator/(int2048 a, const int2048 &b) { return a /= b, a; }

int2048 &int2048::operator%=(const int2048 &other) {
    // x % y = x - (x / y) * y
    int2048 q = *this;
    q /= other;
    int2048 product = q;
    product *= other;
    return minus(product);
}

int2048 operator%(int2048 a, const int2048 &b) { return a %= b, a; }

std::istream &operator>>(std::istream &is, int2048 &n) {
    std::string s;
    is >> s;
    n.read(s);
    return is;
}

std::ostream &operator<<(std::ostream &os, const int2048 &n) {
    int2048 tmp = n;
    if (!tmp.sign) os << '-';
    if (tmp.digits.empty()) { os << '0'; return os; }
    std::printf("%d", tmp.digits.back());
    for (int i = (int)tmp.digits.size() - 2; i >= 0; i--) {
        std::printf("%09d", tmp.digits[i]);
    }
    return os;
}

bool operator==(const int2048 &a, const int2048 &b) {
    return a.sign == b.sign && a.digits == b.digits;
}

bool operator!=(const int2048 &a, const int2048 &b) { return !(a == b); }

bool operator<(const int2048 &a, const int2048 &b) {
    if (a.sign != b.sign) return !a.sign;
    int cmp = a.compareAbs(b);
    return a.sign ? (cmp < 0) : (cmp > 0);
}

bool operator>(const int2048 &a, const int2048 &b) { return b < a; }

bool operator<=(const int2048 &a, const int2048 &b) { return !(b < a); }

bool operator>=(const int2048 &a, const int2048 &b) { return !(a < b); }

} // namespace sjtu
