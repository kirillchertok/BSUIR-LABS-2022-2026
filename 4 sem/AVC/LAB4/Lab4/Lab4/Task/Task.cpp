#include <iostream>

int main()
{
    // Объявление и инициализация массивов
    __int8 A[8] = { 1,2,3,4,5,6,3,8 };
    __int8 B[8] = { 7, 2, 3, 9, 1, 2, 7, 10 };
    __int8 C[8] = { 7, 3, 5, 9, 4, 6, 7, 1 };
    __int16 D[8] = { -21, 1, 14, -2, 5, 8, 2, -2 };
    __int16 F[8] = { 0 };
    __asm {
        xorpd xmm0, xmm0
        xorpd xmm1, xmm1
        xorpd xmm2, xmm2
        xorpd xmm3, xmm3
        xorpd xmm4, xmm4
        xorpd xmm5, xmm5
        xorpd xmm6, xmm6
        xorpd xmm7, xmm7

        movupd xmm3, [A]
        movupd xmm4, [B]
        movupd xmm5, [C]
        movupd xmm6, [D]

        //распаковка
        punpcklbw xmm0, xmm3 // A
        punpcklbw xmm1, xmm4 // B
        punpcklbw xmm2, xmm5 // C

        psrl xmm0, 8
        psrl xmm1, 8
        psrl xmm2, 8

        // (A[i]+B[i])*(C[i]-D[i] ), i = 1...8.
        paddq xmm0, xmm1  // A + B
        psubw xmm2, xmm6  // C - D
        pmullw xmm0, xmm2 // A * C
        movupd[F], xmm0

    }
    std::cout << "Result:" << '\n';
    for (int i = 0; i < 8; i++)
    {
        std::cout << "F[" << i << "]: " << F[i] << '\n';
    }
    std::cout << "C++ result:" << '\n';
    for (int i = 0; i < 8; i++)
    {
        std::cout << (A[i] + B[i]) * (C[i] - D[i]) << '\n';
    }
}