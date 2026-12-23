// main.cpp

#include <cstdint>
#include <iostream>
#include <vector>
#include <string>

constexpr int MOD = 1000000007;

int count_patterns(const std::string& digits) {
    int n = digits.length();
    int64_t res = 0;
    std::vector<int> dict_(100, 0);
    std::vector<int> cnt_(10, 0);
    std::vector<int> revDict_(100, 0);
    std::vector<int> revCnt_(10, 0);

    cnt_.assign(10, 0);
    cnt_[digits[0] - '0']++;

    revCnt_.assign(10, 0);
    for (int i=n-1; i>=2; i--) {
        int cur = digits[i] - '0';
        for (int d=0; d<10; d++) {
            revDict_[cur*10+d] = (revDict_[cur*10+d] + revCnt_[d]) % MOD;
        }
        revCnt_[cur]++;
    }

    for (int i=1; i<n-1; i++) {
        // Calculate result
        for (int Num=0; Num<100; Num++) {
            int revNum = (Num % 10 * 10) + (Num / 10);
            int64_t tmp = ((int64_t)dict_[Num] * revDict_[revNum]) % MOD;
            res = (res + tmp) % MOD;
        }
        // Update dict_s
        if (i == n-2) { continue; }

        int cur;
        cur = digits[i] - '0';
        for (int d=0; d<10; d++) {
            dict_[d*10+cur] = (dict_[d*10+cur] + cnt_[d]) % MOD;
        }
        cnt_[cur]++;

        cur = digits[i+1] - '0';
        revCnt_[cur]--;
        for (int d=0; d<10; d++) {
            revDict_[cur*10+d] = (revDict_[cur*10+d] - revCnt_[d] + MOD) % MOD;
        }
    }
    return res;
}

void test(const std::string& str) {
    std::cout << "Query " << str << ": " << count_patterns(str) << '\n';
}

int main(void) {
    test("122221");
    test("1121211");
    /// center: digits[2] / n = 3
    /// center: digits[3] / n = 5
    /// center: digits[4] / n = 3
    test("123321");
    test("1234560654321");
    test("111111");
    test("123456789");
    test("1221");
    return 0;
}
