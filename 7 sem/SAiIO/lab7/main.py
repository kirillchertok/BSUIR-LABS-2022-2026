from typing import List, Tuple
import math
from collections import deque

from max_match import BipartiteMatching


def solve_assignment_problem(C: List[List[float]], eps: float = 1e-9):
    n = len(C)
    if any(len(row) != n for row in C):
        raise ValueError("Матрица должна быть квадратной.")

    alpha = [0.0 for _ in range(n)]
    beta = [min(C[i][j] for i in range(n)) for j in range(n)]

    def build_J_eq(alpha, beta):
        J = []
        for i in range(n):
            for j in range(n):
                if abs(alpha[i] + beta[j] - C[i][j]) <= eps:
                    J.append((i, j))
        return J

    def edges_to_named(edges):
        return [(f"u{i}", f"v{j}") for (i, j) in edges]

    def matching_to_pairs(matching):
        res = []
        for u, v in matching:
            i = int(u[1:])
            j = int(v[1:])
            res.append((i, j))
        return res

    iteration = 0
    while True:
        iteration += 1

        J_eq = build_J_eq(alpha, beta)
        V1 = [f"u{i}" for i in range(n)]
        V2 = [f"v{j}" for j in range(n)]
        matcher = BipartiteMatching(V1, V2, edges_to_named(J_eq))
        M_named = matcher.max_matching()
        M = matching_to_pairs(M_named)
        M_set = set(M)

        if len(M) == n:
            assignment = sorted(M, key=lambda x: x[0])
            total_cost = sum(C[i][j] for i, j in assignment)
            return assignment, total_cost, alpha, beta

        matched_left = {i for (i, _) in M}

        adj_left_to_right = {i: set() for i in range(n)}
        adj_right_to_left = {j: set() for j in range(n)}
        for (i, j) in J_eq:
            if (i, j) in M_set:
                adj_right_to_left[j].add(i)
            else:
                adj_left_to_right[i].add(j)

        free_left = [i for i in range(n) if i not in matched_left]
        q = deque(free_left)
        I_star = set(free_left)
        J_star = set()
        while q:
            u = q.popleft()
            for v in adj_left_to_right.get(u, ()):
                if v not in J_star:
                    J_star.add(v)
                    for u2 in adj_right_to_left.get(v, ()):
                        if u2 not in I_star:
                            I_star.add(u2)
                            q.append(u2)

        alpha_hat = [1.0 if i in I_star else -1.0 for i in range(n)]
        beta_hat = [-1.0 if j in J_star else 1.0 for j in range(n)]

        theta = math.inf
        for i in I_star:
            for j in range(n):
                if j not in J_star:
                    val = (C[i][j] - alpha[i] - beta[j]) / 2.0
                    if val < theta:
                        theta = val

        if theta == math.inf:
            theta = 0.0

        if abs(theta) < eps:
            theta = eps

        for i in range(n):
            alpha[i] = alpha[i] + theta * alpha_hat[i]
        for j in range(n):
            beta[j] = beta[j] + theta * beta_hat[j]

        if iteration > 2000 * n:
            raise RuntimeError("Слишком много итераций — проверьте корректность входной матрицы.")

if __name__ == "__main__":
    C = [
        [7, 2, 1, 9, 4],
        [9, 6, 9, 5, 5],
        [3, 8, 3, 1, 8],
        [7, 9, 4, 2, 2],
        [8, 4, 7, 4, 8],
    ]

    assignment, total_cost, alpha_final, beta_final = solve_assignment_problem(C)

    print("Оптимальное назначение (строка -> столбец):")
    for i, j in assignment:
        print(f"  {i+1} -> {j+1} ({C[i][j]})")

    print("\nСуммарная стоимость:", total_cost)

    print("\nФинальные двойственные переменные:")
    print("alpha:", alpha_final)
    print("beta:", beta_final)
