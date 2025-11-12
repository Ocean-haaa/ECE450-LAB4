// mult2x2.cpp
#include <ap_int.h>

// 2x2 integer matrix multiply
// A, B: ap_int<8>; C: ap_int<16>
// Keep it simple for HLS & RTL sim (no AXI).
void mult2x2(ap_int<8>  A[2][2],
             ap_int<8>  B[2][2],
             ap_int<16> C[2][2]) {
#pragma HLS INTERFACE ap_ctrl_none port=return
// 完全分割二维数组，确保2个乘法可以并行取数
#pragma HLS ARRAY_PARTITION variable=A complete dim=0
#pragma HLS ARRAY_PARTITION variable=B complete dim=0
#pragma HLS ARRAY_PARTITION variable=C complete dim=0
#pragma HLS PIPELINE II=1

    // 乘加用更宽位宽累加，避免溢出
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
#pragma HLS UNROLL factor=2
            ap_int<16> sum = 0;
            for (int k = 0; k < 2; ++k) {
#pragma HLS UNROLL
                sum += (ap_int<16>)A[i][k] * (ap_int<16>)B[k][j];
            }
            C[i][j] = sum;
        }
    }
}
