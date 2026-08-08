#include <iostream>
#include "conio.h"

const auto SIZE = 8;
int main()
{
    // F[I] = A[I]*C[I]+B[I]*D[I]
    __int8 A[SIZE] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    __int8 B[SIZE] = { 9, 10, 11, 12, 13, 14, 15, 16 };
    __int8 C[SIZE] = { 17, 18, 19, 20, 21, 22, 23, 24 };
    __int16 D[SIZE] = { 25, 2, 7, 8, 10, 6, 11, 12 };

    __int16 F[SIZE] = { 0 };

    __asm {
        movq mm0, [A]
        movq mm1, [B]
        movq mm2, [C]
        movq mm3, [D] 
        punpcklbw mm4, mm0
        punpckhbw mm5, mm0
        punpcklbw mm6, mm1
        punpckhbw mm7, mm1
        pxor mm0, mm0 
        pxor mm1, mm1                                    
        punpcklbw mm0, mm2
        punpckhbw mm1, mm2
        pxor mm2, mm2
        movq mm2, [D + 8]
        psrlw mm0, 8 
        psrlw mm1, 8 
        psrlw mm6, 8 
        psrlw mm4, 8 
        psrlw mm7, 8 
        psrlw mm5, 8 
        pmullw mm0, mm4
        pmullw mm6, mm3
        paddsw mm6, mm0
        movq[F], mm6 
        pmullw mm1, mm5
        pmullw mm7, mm2
        paddsw mm1, mm7
        movq[F + 8], mm1
    }

    for (auto i = 0; i < SIZE; i++)
    {
        printf("F[%d] = %d\n", i + 1, F[i]);
    }
    return 0;
    std::cout << std::endl;

    return 0;
}