import numpy as np

def mul_matrix(Q, A_inv, i):
    rows, cols = Q.shape
    A_prime_inv = np.zeros((rows, cols))

    for row in range(0, rows):
        for col in range(row ,cols):
            elem_Q_1 = Q[row][row]
            elem_Q_2 = Q[row][i]

            elem_A_inv_1 = A_inv[row][col]
            elem_A_inv_2 = A_inv[col][i]

            res = elem_Q_1 * elem_A_inv_1 + elem_Q_2 * elem_A_inv_2 if row != i else elem_Q_1 * elem_A_inv_1
            A_prime_inv[row][col] = res

    return A_prime_inv

def compute_inverse_with_column_replacement(A, x, i):
    try:
        A_inv = np.linalg.inv(A)
    except np.linalg.LinAlgError:
        raise ValueError("Матрица A необратима")

    l = A_inv @ x

    if l[i] == 0:
        raise ValueError("Матрица A' необратима, так как l[i] = 0")

    l_tilde = l.copy()
    l_tilde[i] = -1

    l_hat = -l_tilde / l[i]

    Q = np.eye(A.shape[0])
    Q[:, i] = l_hat

    A_prime_inv = mul_matrix(Q, A_inv, i)

    return A_prime_inv

if __name__ == "__main__":
    A = np.array([
        [1, -1, 0],
        [0, 1, 0],
        [0, 0, 1]
    ], dtype=float)
    # A = np.array([
    #    [1, -1, 1],
    #     [0, 1, 0],
    #     [0, 0, 1]
    # ], dtype=float)
    # A = np.array([
    #     [1, 1, 1],
    #     [1, 1, 1],
    #     [1, 1, 1]
    # ], dtype=float)

    x = np.array([1, 0, 1], dtype=float)
    # x = np.array([0, 0, 0], dtype=float)

    i = 2

    try:
        A_prime_inv = compute_inverse_with_column_replacement(A, x, i)
        print("Обратная матрица A':")
        print(A_prime_inv)
    except ValueError as e:
        print("Ошибка:", e)
