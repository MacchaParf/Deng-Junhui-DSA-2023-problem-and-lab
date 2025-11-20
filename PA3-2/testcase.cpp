#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>

void generate_test_case(int n, int q, int m, std::ofstream& output) {
    // 生成区间和属性值
    for (int i = 0; i < n; ++i) {
        //左端点范围[-m, m]，右端点大于左端点，小于等于m
        int l = rand() % (2 * m + 1) - m;
        int r = rand() % (m - l + 1) + l;
        int v = rand() % 500 + 1;  // 假设属性值在1到500之间
        output << l << " " << r << " " << v << std::endl;
    }

    // 生成询问
    for (int i = 0; i < q; ++i) {
        int a = rand() % (2 * m + 1) - m;
        output << a << std::endl;
    }
}

int main() {
    int n = 10;  // 区间数量
    int q = 40;   // 询问数量
    int m = 30;  // 整数范围

    srand(time(0));  // 初始化随机数生成器

    std::ofstream output("test_case.txt");
    output << n << " " << q << " " << m << std::endl;
    generate_test_case(n, q, m, output);
    output.close();

    return 0;
}