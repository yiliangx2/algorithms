int gcd(int large, int small) {
    int temp = 0;
    while (small != 0) {
        temp = large % small;
        large = small;
        small = temp;
    }
    return large;//欧几里得算法即辗转相除法
}