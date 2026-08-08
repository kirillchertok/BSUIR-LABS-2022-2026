# -*- coding: cp1251 -*-
import numpy as np
from sympy import symbols, core, exp
import random
import tests
import task
import time

def get_jacobi(system_equations: np.array):
    n = system_equations.shape[0]
    x = symbols(f'x:{n}')
    J = np.empty(shape=(n, n), dtype=core.add.Add)
    for i in range(n):
        for j in range(n):
            J[i, j] = system_equations[i].diff(x[j])

    return J


def roots_to_dict(roots, x):
    dict_roots = dict()
    for i in range(len(roots)):
        dict_roots[x[i]] = roots[i]

    return dict_roots



def get_q(fi_equation, approx, e=0.1):
    x_0 = approx[0]
    x_fi = approx[1]
    x = symbols('x:2')
    e = 0.1
    x_1 = random.uniform(x_0 - e, x_0 + e)
    x_2 = random.uniform(x_0 - e, x_0 + e)

    q = (abs(fi_equation.subs({x[0]: x_1, x[1]: x_fi}) - fi_equation.subs({x[0]: x_2, x[1]: x_fi}))) / (abs(x_1 - x_2))
    return q


def iteration_solve(system_equations: np.array, approx, tol=0.00001, verbose=0):
    if verbose == 1:
        print('\niteration method computing...')
        start = time.time()

    n = system_equations.shape[0]
    x = symbols(f'x:{n}')

    fi_equations = system_equations[1]

    prev_roots = np.zeros(shape=(n, ))
    curr_roots = list(approx)

    errors = np.zeros(shape=(n, ))
    error = tol * 10000

    J = get_jacobi(system_equations[0])
    jacobi_values = np.zeros(shape=(n, n))

    roots_d = roots_to_dict(curr_roots, x)

    for i in range(n):
        for j in range(n):
            jacobi_values[i, j] = J[i, j].subs(roots_d)

    # compute q
    if verbose == 1:
        q_1 = float(get_q(fi_equations[0], (approx[0], approx[1]), 0.1))
        q_2 = float(get_q(fi_equations[1], (approx[1], approx[0]), 0.1))
        print(f"q_1 = {'%.4f' % q_1}")
        print(f"q_2 = {'%.4f' % q_2}")
        if q_1>=1 or q_2>=1:
            print("q is greater than 1")
            return None, None

    iteration = 0
    while error > tol:
        prev_roots = curr_roots.copy()
        roots_d = roots_to_dict(curr_roots, x)
        for i in range(n):
            try:
                curr_roots[i] = float(fi_equations[i].subs(roots_d))
            except TypeError:
                print("some complex numbers")

            errors[i] = abs(prev_roots[i] - curr_roots[i])
            roots_d = roots_to_dict(curr_roots, x)

        error = np.amax(errors)
        iteration += 1

    if verbose == 1:
        print('stopped iteration method\n')
        end = time.time()-start

    return curr_roots, iteration,end



def newton_solve(system_equations: np.array, approx, tol=0.00001):
    start = time.time()
    n = system_equations.shape[0]
    x = symbols(f'x:{n}')

    J = get_jacobi(system_equations)

    error = tol * 10000
    iteration = 0
    roots = approx
    while error > tol:
        iteration += 1

        roots_d = roots_to_dict(roots, x)
        jacobi_values = np.zeros(shape=(n, n))
        for i in range(n):
            for j in range(n):
                jacobi_values[i, j] = J[i, j].subs(roots_d)

        jacobi_det = np.linalg.det(jacobi_values)
        print(f"Jacobi det = {'%.4f' % jacobi_det}")
        if not jacobi_det:
            print("det equal 0. Can't solve system")
            exit(0)

        F = np.zeros(shape=(n, ))
        for i in range(0, n):
            F[i] = system_equations[i].subs(roots_d)

        delta_x = np.zeros(shape=(n, ), dtype=float)
        delta_x = np.linalg.solve(jacobi_values, -1 * F)

        roots = delta_x + roots
        error = np.amax(abs(delta_x))

    end = time.time() - start
    return roots, iteration,end

def print_list(ls, ):
    output = [el for el in ls]
    return output

system = task.get_system()
approx = task.approx

#print(np.linalg.solve(system[0], system[1]))
print(f"\t\tНачальное приближение: {approx}")
iteration_ans = iteration_solve(system, approx, verbose=1)
print("\t\t*** Метод простой итерации: ***")
print(f"Время выполнения : {iteration_ans[2]}")
print("Корни уравнения :")
for ans in iteration_ans[0]:
    print('%.4f' % ans)
print(f"Количество итераций: {iteration_ans[1]}")

for i in range(2):
    print('-' * 20)


print(f"\t\tНачальное приближение: {approx}")
newton_ans = newton_solve(system[0], approx)
print("\t\t*** Метод Ньютона: ***")
print(f"Время выполнения : {newton_ans[2]}")
print("Корни уравнения :")
for ans in newton_ans[0]:
    print('%.4f' % ans)
print(f"Количество итераций: {newton_ans[1]}")