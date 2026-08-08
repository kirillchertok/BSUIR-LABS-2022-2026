import numpy as np

k = 5
E = 0.0001

C = np.array([
    [0.0100000000000, 0, -0.0200000000000, 0, 0],
    [0.0100000000000, 0.0100000000000, -0.0200000000000, 0, 0],
    [0, 0.0100000000000, 0.0100000000000, 0, -0.0200000000000],
    [0, 0, 0.0100000000000, 0.0100000000000, 0],
    [0, 0, 0, 0.0100000000000, 0.0100000000000]
])

D = np.array([
    [1.3300000000000, 0.2100000000000, 0.1700000000000, 0.1200000000000, -0.1300000000000],
    [-0.1300000000000, -1.3300000000000, 0.1100000000000, 0.1700000000000, 0.1200000000000],
    [0.1200000000000, -0.1300000000000, -1.3300000000000, 0.1100000000000, 0.1700000000000],
    [0.1700000000000, 0.1200000000000, -0.1300000000000, -1.3300000000000, 0.1100000000000],
    [0.1100000000000, 0.6700000000000, 0.1200000000000, -0.1300000000000, -1.3300000000000]
])

b = np.array([2])

#A = k * C + D
A = np.array([2])

def check_accuracy(w, x):
    for i in range(len(x)):
        if (abs(x[i] - w[i]) / abs(x[i])) >= 0.0001:
            return False
        else:
            print(f"|{x[i]} - {w[i]}| < 0.0001")
    return True

def iteration_method(matrix_a, answers_b, error=0.0001, verbose=0):
    A, b = np.array(matrix_a, dtype=float), np.array(answers_b, dtype=float)
    ar_size = len(A)
    A, B = check_zeros_diag(A), np.empty(shape=A.shape)
    for i in range(ar_size):
        for j in range(ar_size):
            if i == j:
                B[i, j] = 0
            else:
                B[i, j] = (-1) * A[i, j] / A[i, i]
    c = np.empty(shape=b.shape[0])
    for i in range(len(c)):
        c[i] = b[i] / A[i, i]
    c = c.reshape((ar_size, 1))
    if check_convergence(B):
        if verbose == 1:
            print('X solution converges by spectrum')
    elif norm_convergence(B):
        if verbose == 1:
            print('X solution converges by its norm')
    else:
        raise Exception("Can't find roots, bcs not converges")
    errors_x = np.empty(shape=ar_size)
    e = 1
    x_current = c.copy()
    iteration = 0
    while e > error:
        iteration += 1
        x_prev = x_current.copy()
        for i in range(ar_size):
            x_current[i] = c[i]
            for j in range(ar_size):
                x_current[i][0] += B[i, j] * x_prev[j][0]
        for i in range(ar_size):         # calculate error
            errors_x[i] = abs(x_prev[i][0] - x_current[i][0])
        errors_y = abs(A.dot(x_current).reshape(ar_size, ) - b)
        e = np.amax(errors_x) + np.amax(errors_y)
    return x_current, iteration


def print_matrix(matrix):
    A = np.array(matrix)
    n = A.shape[0]
    m = A.shape[1]

    for i in range(n):
        for j in range(m):
            print('{:>6}'.format(A[i, j]), end='')
        print()


def print_equation(matrix_a, answers_b):
    A = np.array(matrix_a)
    b = np.array(answers_b)

    n = A.shape[0]
    m = A.shape[1]

    for i in range(n):
        for j in range(m):
            print(f'{A[i, j]:>10.4f}', end='')
        print(f' --> {b[i]:>10.4f}')
    print()


def print_x(ls):
    ls = np.array(ls)
    print(f'X = [', end='')
    for i in ls:
        print(f'{i:>10.4f},', end='')
    print(f']')


def norm_column(matrix_a):
    A = np.array(matrix_a, dtype=float)
    n = len(A)
    norms = np.zeros(shape=A.shape)
    for j in range(n):
        for i in range(n):
            norms[j] += abs(A[i, j])
    norm = np.amax(norms)
    return norm


def norm_row(matrix_a):
    A = np.array(matrix_a, dtype=float)
    n = len(A)
    norms = np.zeros(shape=A.shape)
    for i in range(n):
        for j in range(n):
            norms[i] += abs(A[i, j])
    norm = np.amax(norms)
    return norm


def norm_quad(matrix_a):
    A = np.array(matrix_a, dtype=float)
    n = len(A)
    quad = 0
    for i in range(n):
        for j in range(n):
            quad += abs(A[i, j]) ** 2
    quad = quad ** 1 / 2
    return quad


def norm_trace(matrix_a):
    A = np.array(matrix_a, dtype=float)
    n = A.shape[0]
    for i in range(n):
        row_sum = 0
        col_sum = 0
        for j in range(n):
            if i == j:
                continue
            row_sum += abs(A[i, j])
            col_sum += abs(A[j, i])
        if not ((row_sum < abs(A[i, i])) or (col_sum < abs(A[i, i]))):
            return False
    return True


def norm_convergence(matrix_a):
    A = np.array(matrix_a, dtype=float)
    if (norm_column(A) < 1) or (norm_row(A) < 1) or (norm_quad(A) < 1):
        return True
    return False


def find_spectrum(matrix_a):
    A = np.array(matrix_a, dtype=float)
    eigen_values = np.linalg.eig(A)[0]
    max_eig = np.amax(abs(eigen_values))
    return max_eig


def check_convergence(matrix_a):
    A = np.array(matrix_a, dtype=float)
    if find_spectrum(A) < 1:
        return True
    return False


def swap_columns(a, i, j):
    for k in range(len(a)):
        a[k][i], a[k][j] = a[k][j], a[k][i]


def check_zeros_diag(matrix):
    nstr = len(matrix)
    for i in range(0, nstr):
        if matrix[i][i] == 0:
            check = True
            for j in range(0, nstr):
                if matrix[i][j] != 0 and matrix[j][i] != 0:
                    swap_columns(matrix, i, j)
                    check = False
                    print(matrix)
                    break
            if check:
                raise Exception(f'Zeros (0) on main diagonal!\nPlace: A[{i}, {i}] Can\'t calculate solution')
    return matrix

def zeidels_method(matrix_a, answers_b, error=0.0001, verbose=0):
    A, b = np.array(matrix_a, dtype=float), np.array(answers_b, dtype=float)
    ar_size = len(A)
    A, B = check_zeros_diag(A), np.empty(shape=A.shape)
    for i in range(ar_size):
        for j in range(ar_size):
            if i == j:
                B[i, j] = 0
            else:
                B[i, j] = (-1) * A[i, j] / A[i, i]
    c = np.empty(shape=b.shape[0])
    for i in range(len(c)):
        c[i] = b[i] / A[i, i]
    c = c.reshape((ar_size, 1))
    if check_convergence(B):
        if verbose == 1:
            print('X solution converges by spectrum')
    elif norm_convergence(B):
        if verbose == 1:
            print('X solution converges by its norm')
    else:
        raise Exception("Can't find roots, bcs not converges")
    x_current, e = np.zeros(shape=c.shape, dtype=float), 1
    x_current[0, 0] = c[0, 0]
    iteration = 0
    while e > error:
        iteration += 1
        error_x = 0  # set big value for error
        for i in range(ar_size):
            x_prev = x_current[i, 0]  # save prev to calc error
            x_current[i, 0] = c[i, 0]
            for j in range(ar_size):
                x_current[i][0] += B[i, j] * x_current[j][0]
            if abs(x_prev - x_current[i, 0]) > error_x:
                error_x = abs(x_prev - x_current[i, 0])
        errors_y = abs(A.dot(x_current).reshape((ar_size,)) - b)
        e = (np.amax(errors_y) + error_x) / 2
    return x_current, iteration

print('Default matrix')
print_equation(A, b)

#print(A)

# Real exactly solution
x_real = np.linalg.solve(A, b)
print(f'Real Accurate solution *X*\n{x_real}')

# Iteration method
print('#' * 50)
x_iteration = iteration_method(A, b, E, 1)

print('#' * 50)
print(f'----Iteration method result----\nX = {x_iteration[0].reshape((1, x_iteration[0].shape[0]))}\n '
      f'Done in {x_iteration[1]} iterations')

# Gauss - seidel method
print('#' * 50)
x_zeidel = zeidels_method(A, b, E, 1)

print('#' * 50)
print(f'----Zeidels method result----\nX = {x_zeidel[0].reshape((1, x_zeidel[0].shape[0]))}\n'
      f'Done in {x_zeidel[1]} iterations')

check_accuracy(x_iteration[0], x_real)