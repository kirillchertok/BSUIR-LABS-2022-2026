#include <iostream>

int main()
{
    // Объявление и инициализация массивов
    __int8 A[8] = { 1,2,3,4,5,6,3,8 };
    __int8 B[8] = { 7, 2, 3, 9, 1, 2, 7, 10 };
    __int8 C[8] = { 7, 3, 5, 9, 4, 6, 7, 1 };
    __int16 D[16] = { -21, 1, 14, -2, 5, 8, 2, -2 };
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

        punpcklbw xmm0, xmm3
        punpcklbw xmm1, xmm4 
        punpcklbw xmm2, xmm5 

        psrl xmm0, 8
        psrl xmm1, 8
        psrl xmm2, 8

        pmullw xmm0, xmm2
        pmullw xmm1, xmm6
        paddw xmm0, xmm1
        movupd[F], xmm0

    }
    std::cout << "Result:" << '\n';
    for (int i = 0; i < 8; i++)
    {
        std::cout << "F[" << i << "]: " << F[i] << '\n';
    }
}
