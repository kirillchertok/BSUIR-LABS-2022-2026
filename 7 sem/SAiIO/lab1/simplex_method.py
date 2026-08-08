import numpy as np
import math

def simplex_method(A, C_T, X_T, B, b=None, max_iter=200, tol=1e-9):
    A = np.array(A, dtype=float)
    C_T = np.array(C_T, dtype=float)
    B = np.array(B, dtype=int)

    m, n = A.shape
    if B.size != m:
        raise ValueError("Размер B должен равняться числу строк m.")

    if b is None:
        if X_T is None:
            raise ValueError("Нужен либо b, либо X_T для восстановления правой части.")
        X_T = np.array(X_T, dtype=float)
        b = A.dot(X_T)
    b = np.array(b, dtype=float)

    for iteration in range(max_iter):
        AB = np.zeros((m, m), dtype=float)
        for i in range(m):
            for j in range(m):
                AB[i, j] = A[i, B[j]]

        try:
            AB_inv = np.linalg.inv(AB)
        except np.linalg.LinAlgError:
            X = np.zeros(n, dtype=float)
            if X_T is not None:
                X = np.array(X_T, dtype=float)
            return X, B

        x_B = AB_inv.dot(b)

        X = np.zeros(n, dtype=float)
        for i in range(m):
            X[B[i]] = x_B[i]

        C_B = np.zeros(m, dtype=float)
        for i in range(m):
            C_B[i] = C_T[B[i]]

        u = C_B.dot(AB_inv)

        r = np.zeros(n, dtype=float)
        for j in range(n):
            a_col = A[:, j]
            r[j] = C_T[j] - u.dot(a_col)

        entering = -1
        for j in range(n):
            if r[j] > tol:
                entering = j
                break

        if entering == -1:
            return X, B

        a_enter = A[:, entering]
        z = AB_inv.dot(a_enter)

        theta = np.full(m, np.inf)
        for i in range(m):
            if z[i] > tol:
                theta[i] = x_B[i] / z[i]
            else:
                theta[i] = np.inf

        theta_min = np.min(theta)
        if math.isinf(theta_min):
            return [None], [None]

        leave_idx = int(np.argmin(theta))

        B[leave_idx] = entering

        x_B = x_B - theta_min * z
        x_B[leave_idx] = theta_min
        X = np.zeros(n, dtype=float)
        for i in range(m):
            X[B[i]] = x_B[i]

        X_T = X.copy()

    return X, B
