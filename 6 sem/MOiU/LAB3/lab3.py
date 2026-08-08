import sys
import numpy as np
import lab2

A = np.array([[1, 1, 1], [2, 2, 2]])
# b = np.array([[0], [0]])
b = np.array([[-1], [-1]])
c = np.array([1, 0, 0])

def get_basis_matrix(A, B):
    A_b = A[:, B - 1]
    return A_b

def get_basis_plan(c, A, b):
    for index in range(len(b)):
        if b[index] < 0:
            b[index] *= -1
            A[index] *= -1

    m = A.shape[0]
    n = A.shape[1]

    c_dashed = np.array([0 if i < n else -1 for i in range(n + m)])
    a_dashed = np.append(A, np.eye(2), axis=1)

    x_dop = np.append(np.array([0 for _ in range(n)]), b)
    B = np.array([n + i for i in range(m)])

    x, B = lab2.simplex_method(a_dashed, c_dashed, x_dop, B)
    if x[0] == None or B[0] == None:
        return None
    a_tran = a_dashed.transpose()
    a_basis_inv = np.linalg.inv(get_basis_matrix(a_dashed, B))

    for i in range(m):
        if x[n + i] != 0:
            print("Задача несовместна")
            sys.exit()

    x = x[:n]
    while True:
        basis = [j < n for j in B]
        if all(basis):
            result = {
                'X_T': x,
                'B': B,
                'A': A,
                'b': b
            }
            return result

        k = None
        for i in range(len(B)):
            if B[i] >= n:
                k = i
                break
                
        if k is None:
            break

        found = False
        a_basis_inv = np.linalg.inv(get_basis_matrix(a_dashed, B))
        for j in range(n):
            if j not in B:
                l_j = np.dot(a_basis_inv, a_dashed[:, j])
                if l_j[k] != 0:
                    B[k] = j
                    found = True
                    break

        if not found:
            A = np.delete(A, k, 0)
            b = np.delete(b, k, 0)
            a_dashed = np.delete(a_dashed, k, 0)
            B = np.delete(B, k)
            m -= 1
            n = A.shape[1]

if __name__ == '__main__':
    answ = get_basis_plan(c, A, b)
    for key, value in answ.items():
        print(f"{key}: {value}")