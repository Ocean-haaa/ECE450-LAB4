// tb_mult2x2.cpp
#include <cstdio>
#include <cstdlib>
#include <ap_int.h>

extern void mult2x2(ap_int<8>  A[2][2],
                    ap_int<8>  B[2][2],
                    ap_int<16> C[2][2]);

static bool test_case(const ap_int<8> A[2][2], const ap_int<8> B[2][2]) {
    ap_int<16> expected[2][2];
    ap_int<16> actual[2][2];

    // golden: int16 计算
    for (int i=0;i<2;i++) {
        for (int j=0;j<2;j++) {
            ap_int<16> s = 0;
            for (int k=0;k<2;k++) s += (ap_int<16>)A[i][k] * (ap_int<16>)B[k][j];
            expected[i][j] = s;
        }
    }

    // DUT
    ap_int<8>  AA[2][2]; ap_int<8>  BB[2][2];
    for (int i=0;i<2;i++) for (int j=0;j<2;j++){ AA[i][j]=A[i][j]; BB[i][j]=B[i][j]; }
    mult2x2(AA, BB, actual);

    // 打印并比较（显式转 int，避免格式化问题）
    std::printf("A=[%d %d; %d %d], B=[%d %d; %d %d]\n",
        (int)A[0][0],(int)A[0][1],(int)A[1][0],(int)A[1][1],
        (int)B[0][0],(int)B[0][1],(int)B[1][0],(int)B[1][1]);

    std::printf("Expected=[%d %d; %d %d]\n",
        (int)expected[0][0],(int)expected[0][1],(int)expected[1][0],(int)expected[1][1]);
    std::printf("Actual  =[%d %d; %d %d]\n",
        (int)actual[0][0],(int)actual[0][1],(int)actual[1][0],(int)actual[1][1]);

    bool ok=true;
    for (int i=0;i<2;i++)
        for (int j=0;j<2;j++)
            if (expected[i][j] != actual[i][j]) ok=false;

    std::printf(ok ? "PASS\n\n" : "MISMATCH!\n\n");
    return ok;
}

int main() {
    // 用 C++ 标准写法定义用例（不要用 C99 compound literal）
    ap_int<8> A1[2][2] = {{1, 3}, {2, 4}};
    ap_int<8> B1[2][2] = {{5, 7}, {6, 8}};
    if (!test_case(A1, B1)) return 1;

    ap_int<8> A2[2][2] = {{1, 2}, {3, 4}};
    ap_int<8> B2[2][2] = {{1, 0}, {0, 1}};
    if (!test_case(A2, B2)) return 1;

    ap_int<8> A3[2][2] = {{127, -128}, {-128, 127}};
    ap_int<8> B3[2][2] = {{1, 0}, {0, 1}};
    if (!test_case(A3, B3)) return 1;

    ap_int<8> A4[2][2] = {{-128, -128}, {-128, 127}};
    ap_int<8> B4[2][2] = {{1, 3}, {-3, 127}};
    if (!test_case(A4, B4)) return 1;

    return 0;
}
