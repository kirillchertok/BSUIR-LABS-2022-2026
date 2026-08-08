import numpy as np
import math
from simplex_method import simplex_method

def gomory_cut(A, C_T, b):
    m, n = A.shape
    
    # ШАГ 1: Решаем задачу ЛП без условий целочисленности
    initial_basis = np.arange(n - m, n)
    initial_solution = np.zeros(n)
    X_opt, B_opt = simplex_method(A, C_T, initial_solution, initial_basis.copy(), b)
    
    # ШАГ 2: Проверяем результат симплекс-метода
    if X_opt[0] is None:
        return None, None
    
    # ШАГ 3: Проверяем целочисленность решения
    is_integer = True
    fractional_component_idx = -1
    fractional_component_pos = -1
    
    for i in range(len(B_opt)):
        if not math.isclose(X_opt[B_opt[i]], round(X_opt[B_opt[i]]), abs_tol=1e-6):
            is_integer = False
            fractional_component_idx = B_opt[i]
            fractional_component_pos = i
            break
    
    if is_integer:
        return None, None
    
    # ШАГ 4-5: Находим дробную компоненту
    k = fractional_component_pos
    i = fractional_component_idx
    
    # ШАГ 6-7: Разбиваем матрицу на базисную и небазисную части
    A_B = np.zeros((m, m))
    non_basis_indices = []
    
    for row_idx in range(m):
        for col_idx in range(m):
            A_B[row_idx, col_idx] = A[row_idx, B_opt[col_idx]]
    
    for j in range(n):
        if j not in B_opt:
            non_basis_indices.append(j)
    
    A_N = np.zeros((m, len(non_basis_indices)))
    for row_idx in range(m):
        for col_idx, var_idx in enumerate(non_basis_indices):
            A_N[row_idx, col_idx] = A[row_idx, var_idx]
    
    # ШАГ 8: Находим обратную базисную матрицу
    try:
        A_B_inv = np.linalg.inv(A_B)
    except np.linalg.LinAlgError:
        return None, None
    
    # ШАГ 9: Находим произведение матриц Q = A_B^{-1} * A_N
    Q = A_B_inv @ A_N
    
    # ШАГ 10: Выделяем k-ю строку
    l = Q[k, :]
    
    # ШАГ 11: Строим отсекающее ограничение
    coefficients = np.zeros(n + 1)
    rhs = X_opt[i] - math.floor(X_opt[i])
    
    for p in range(len(non_basis_indices)):
        var_idx = non_basis_indices[p]
        fractional_part = l[p] - math.floor(l[p])
        coefficients[var_idx] = fractional_part
    
    coefficients[n] = -1
    
    return coefficients, rhs

if __name__ == "__main__":
    A = np.array([
        [3, 2, 1, 0],
        [-3, 2, 0, 1]
    ])
    
    C_T = np.array([0, 1, 0, 0])
    b = np.array([6, 0])
    
    coefficients, rhs = gomory_cut(A, C_T, b)
    
    if coefficients is not None and rhs is not None:
        print(coefficients)
        print(rhs)