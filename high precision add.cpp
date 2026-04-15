#include <iostream>
using namespace std;

string add(string a, string b) {
    long long len = max(a.size(), b.size());
    long long carry = 0;//carry是进位的意思
    string c = "";
    while (a.size() < len) a = '0' + a;
    while (b.size() < len) b = '0' + b;//补齐位数
    for (long long i = len - 1; i >= 0; i--) {
        long long sum = (a[i] - '0') + (b[i] - '0') + carry;//减零用于将字符转为数字
        carry = sum / 10;
        c = char(sum % 10 + '0') + c;
    }
    if (carry) c = '1' + c;
    return c;
}