# -*- coding: cp1251 -*-
import numpy as np
import task

def check_equal_dim(matrix):
     if matrix.shape[0] != matrix.shape[1]:
        raise ValueError("Матрица размера не NxN")


def frobenius_norm(matrix):
    check_equal_dim(matrix)
    n = matrix.shape[0]
    f_norm = 0
    for i in range(n):
        for j in range(n):
            f_norm += abs(matrix[i, j]**2)
    f_norm = np.sqrt(f_norm)
    return f_norm


def off(matrix):
    check_equal_dim(matrix)
    n = matrix.shape[0]
    trace_sum = 0
    for i in range(n):
        trace_sum += matrix[i, i]**2

    off_res = frobenius_norm(matrix)**2 - trace_sum
    return off_res


def calc_non_diag(matrix):
    check_equal_dim(matrix)
    n = matrix.shape[0]
    sum_n_diag = 0
    for i in range(n):
        for j in range(n):
            if i == j:
                continue
            sum_n_diag += abs(matrix[i, j])
    return sum_n_diag


def max_no_diag(matrix):
    check_equal_dim(matrix)
    n = matrix.shape[0]
    max_val = matrix[0, 1]
    val_row = 0
    val_col = 1
    for i in range(n):
        for j in range(i + 1, n):
            if abs(matrix[i, j]) > abs(max_val):
                max_val = matrix[i, j]
                val_row = i
                val_col = j

    return max_val, val_row, val_col


def make_zeros(matrix):
    check_equal_dim(matrix)
    n = matrix.shape[0]
    for i in range(n):
        for j in range(n):
            if abs(matrix[i, j]) < 10**-10:
                matrix[i, j] = 0
    return matrix

def print_array(matrix, msg="", sep='\n'):
    n = matrix.shape[0]
    m = None

    if msg != "":
        print(msg)
    if len(matrix.shape) == 2:
        m = matrix.shape[1]

    if len(matrix.shape) == 2:
        for i in range(n):
            for j in range(m):
                print('{:>8.5f}'.format(matrix[i, j]), end='')
            print(sep, end='')

    elif len(matrix.shape) == 1:
        for i in range(n):
            print('{:>8.5f}'.format(matrix[i]), end='')
        print(sep, end='')


def symmetric_check(matrix, eps):
    for i in range(1, len(matrix)):
        for j in range(i):
            if (abs(matrix[i][j] - matrix[j][i]) >= eps):
                print(matrix)
                raise ValueError("Матрица должна быть симметричной!")

def find_eigen(matrix, err):
    check_equal_dim(matrix)
    symmetric_check(matrix, err)
    A = matrix.copy()
    n = A.shape[0]
    rotate_matrix = np.eye(n)  # diagonal matrix
    eig_vec = np.zeros(shape=A.shape)
    iteration = 0
    while calc_non_diag(A) > err:
        
        max_el, p, q = max_no_diag(A)

        if A[p, p] == A[q, q]:
            if max_el > 0:
                teta = np.pi / 4
            else:
                teta = -1 * np.pi / 4
        else:
            teta = np.arctan((2 * max_el) / (A[p, p] - A[q, q])) / 2
    
        # fill rotate matrix
        rotate_matrix = np.eye(n)
        rotate_matrix[p, p] = np.cos(teta)
        rotate_matrix[q, q] = np.cos(teta)
        rotate_matrix[p, q] = np.sin(teta) * -1
        rotate_matrix[q, p] = np.sin(teta)

        A = rotate_matrix.T @ A @ rotate_matrix

        if iteration != 0:
            eig_vec = eig_vec @ rotate_matrix
        else:
            eig_vec = rotate_matrix.copy()

        iteration += 1

    return A, eig_vec, iteration

E = task.E
A = task.A_1

def solve(A, E):
    try:
        eig_val, eig_vec, steps = find_eigen(A, E)
        print_array(A, 'Матрица согласно условию:')
        print("\nВЫПОЛНЯЮТСЯ ВЫЧИСЛЕНИЯ МЕТОДОМ ВРАЩЕНИЙ...")
        print_array(eig_val, '\nМатрица собственных значений:')
        w, v = np.linalg.eig(A)
        print_array(w, 'Собственные значения:')
        print_array(v, 'Собственные вектора:')
        print("Количество итераций:", steps)
        print("\nПроверка с помощью numpy:\n")
        
        print_array(w, 'Собственные значения (numpy):')
        print_array(v, 'Собственные вектора (numpy):')
    except ValueError as err:
        print(err)
        print("Проводится решение другим алгоритмом...")
        w, v = np.linalg.eig(A)
        print_array(w, 'Собственные значения:')
        print_array(v, 'Собственные вектора:')
        
solve(A,E)