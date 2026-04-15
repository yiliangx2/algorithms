#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;

string multi(string a, string b) {
    long long len_a = a.size(), len_b = b.size();
    long long len = len_a + len_b;
    while (a.size() < len) a = '0' + a;
    while (b.size() < len) b = '0' + b;//补前导零
    reverse(a.begin(), a.end()); reverse(b.begin(), b.end());
    int c[len];
    memset(c, 0, sizeof(c));
    for (long long i = 0; i < len_a; i++) {
        for (long long j = 0; j < len_b; j++) {
            c[i + j] += (a[i] - '0') * (b[j] - '0');
        }
    }
    for (long long i = 0; i < len; i++) {
        c[i + 1] += c[i] / 10;
        c[i] = c[i] % 10;
    }
    string ans;
    for (long long i = 0; i < len; i++) {
        ans += char(c[i] + '0');
    }
    reverse(ans.begin(), ans.end());
    long long pos = 0;
    while (!ans.empty() && ans[pos] == '0') pos++;
    if (pos == ans.size()) return "0";
    return ans.substr(pos);
}