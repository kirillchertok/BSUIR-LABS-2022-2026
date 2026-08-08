import numpy as np

def allocate_resources(A, P, Q):
    B = np.zeros((P+1, Q+1), dtype=int)
    C = np.zeros((P+1, Q+1), dtype=int)

    # Шаг 1: Прямой ход (заполнение матриц B и C)
    for p in range(1, P+1):
        for q in range(0, Q+1):
            if p == 1:
                B[p][q] = A[p-1][q]
                C[p][q] = q
            else:
                max_profit = -float('inf')
                best_i = 0
                for i in range(q+1):
                    profit = A[p-1][i] + B[p-1][q-i]
                    if profit > max_profit:
                        max_profit = profit
                        best_i = i
                B[p][q] = max_profit
                C[p][q] = best_i
    print(f"Максимальная прибыль: {B[P][Q]}")

    # Шаг 2: Обратный ход (поиск оптимального распределения)
    q = Q
    p = P
    allocation = []
    while p > 0:
        allocation.append(C[p][q])
        q -= C[p][q]
        p -= 1

    allocation.reverse()
    print(f"Оптимальное распределение ресурсов: {allocation}")

    print(A)
    print(B)
    print(C)

    return B[P][Q], allocation

A = [
    [0, 2, 4, 5, 5],
    [0, 3, 5, 6, 6],
    [0, 1, 3, 6, 8]
]
P = 3
Q = 4

max_profit, allocation = allocate_resources(A, P, Q)
