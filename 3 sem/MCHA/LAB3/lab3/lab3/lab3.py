import numpy as np

def check_accuracy(w, x):
    for i in range(len(x)):
        if (abs(x[i] - w[i]) / abs(x[i])) >= 0.0001:
            return False
        else:
            print(f"|{x[i]} - {w[i]}| < 0.0001")
    return True

from sympy import symbols, lambdify,div, degree, diff

interval = (-10, 10)

a = 9.57496
b = -243.672
c = 773.65

x = symbols('x')
y = x ** 3 + a * x ** 2 + b * x + c


def traverse_list(ls, a):
    if type(ls) == tuple:
        if ls[0] != 0 or ls[1] != 0:
            a.append(ls)
        return
    for i in range(len(ls)):
        traverse_list(ls[i], a)


def get_clean_intervals(ls, a):
    traverse_list(ls, a)
    return a


def get_sturm_row(equation):
    sturm_row = list()
    y = equation
    sturm_row.append(y)

    y_2 = diff(y)
    sturm_row.append(y_2)

    r = y_2
    while degree(r) > 0:
        r = div(y, y_2)[1] * (-1)  # get remain
        sturm_row.append(r)
        y = y_2
        y_2 = r
    return sturm_row


def get_root_small_interval(sturm_row, interval: tuple):
    result_intervals = []
    digit_changes = [0, 0]

    for inter_num, inter in enumerate(interval):
        func_values = list()
        prev_val = 0
        current_val = 0
        for i, func in enumerate(sturm_row):
            func_values.append(func.subs('x', inter))

            if i == 0:
                prev_val = func_values[i]
                continue
            current_val = func_values[i]

            if prev_val == 0:
                prev_val = current_val
                continue
            if current_val == 0:
                continue

            if prev_val * current_val < 0:
                digit_changes[inter_num] += 1
            prev_val = current_val

    if digit_changes[0] == digit_changes[1]:
        return 0, 0

    if abs(digit_changes[1] - digit_changes[0]) == 1:
        return interval[0], interval[1]
    else:
        middle = float(interval[1] - interval[0]) / 2
        result_intervals.append(get_root_small_interval(sturm_row, (interval[0], interval[0] + middle)))
        result_intervals.append(get_root_small_interval(sturm_row, (interval[0] + middle, interval[1])))

    return result_intervals


def get_root_intervals(sturm_row, interval: tuple):
    root_intervals = list()
    digit_change_times = dict()
    for i in range(interval[0], interval[1] + 1):
        func_values = list()
        digit_changes_count = 0
        for num, func in enumerate(sturm_row):
            func_values.append(func.subs('x', i))
            if num == 0:
                continue
            if func_values[num] * func_values[num - 1] < 0:
                digit_changes_count += 1

        digit_change_times[i] = digit_changes_count

    for i in range(interval[0] + 1, interval[1] + 1):

        if digit_change_times[i - 1] - digit_change_times[i] > 1:
            result_intervals = get_root_small_interval(sturm_row, (i - 1, i))
            clean_upped_intervals = []
            clean_upped_intervals = get_clean_intervals(result_intervals, clean_upped_intervals)

            for inter in clean_upped_intervals:
                root_intervals.append(list(inter))

        elif digit_change_times[i - 1] != digit_change_times[i]:
            root_intervals.append([i - 1, i])

    for i in range(1, len(root_intervals)):
        if root_intervals[i][0] == root_intervals[i - 1][1]:
            root_intervals[i][0] = root_intervals[i][0] + 0.00001

    return root_intervals

def bisection(function, interval: tuple, tol=0.0001):
    x, y = symbols('x y')
    a, b = interval[0], interval[1]
    mid = (a + b) / 2
    f = lambdify(x, function, "numpy")
    if f(a) * f(b) > 0:
        raise Exception(f"Bisection method couldn't solve f(x) = 0, "
                        f"because f(a) * f(b) = {f(a) * f(b)} >= 0\n"
                        f"--> more than 1 root on ({(a, b)}) or no roots)")
    x_delta = tol * 2
    iteration = 1
    while f(mid) > tol or x_delta > tol:
        if f(a) == 0:
            return a, iteration
        elif f(b) == 0:
            return b, iteration
        elif f(mid) == 0:
            return mid, iteration

        if f(a) * f(mid) < 0:
            b = mid
        elif f(b) * f(mid) < 0:
            a = mid

        x_delta = mid
        mid = (a + b) / 2

        x_delta = abs(x_delta - mid)
        iteration += 1

    return mid, iteration


def secant(function, interval: tuple, tol=0.0001):
    x, y = symbols('x y')
    a, b = interval[0], interval[1]
    f = lambdify(x, function, "numpy")
    if f(a) * f(b) > 0:
        raise Exception(f"Secant method couldn't solve f(x) = 0, "
                        f"because f(a) * f(b) = {f(a) * f(b)} >= 0\n"
                        f"--> more than 1 root on ({(a, b)}) or no roots)")

    x_sec = a - (f(a) * (b - a)) / (f(b) - f(a))

    x_delta = 0
    iteration = 1
    while abs(f(x_sec)) > tol or x_delta > tol:
        if f(a) == 0:
            return a, iteration
        elif f(b) == 0:
            return b, iteration
        elif f(x_sec) == 0:
            return x_sec, iteration

        if f(x_sec) * f(a) < 0:
            b = x_sec
        elif f(x_sec) * f(b) < 0:
            a = x_sec

        x_delta = x_sec
        x_sec = a - (f(a) * (b - a)) / (f(b) - f(a))

        x_delta = abs(x_delta - x_sec)
        iteration += 1

    return x_sec, iteration


def newton(function, interval, tol=0.0001):
    x, y = symbols('x y')
    a, b = interval[0], interval[1]
    f = lambdify(x, function, 'numpy')

    if f(a) * f(b) > 0:
        raise Exception(f"Newton method couldn't solve f(x) = 0, "
                        f"because f(a) * f(b) = {f(a) * f(b)} >= 0\n"
                        f"--> more than 1 root on ({(a, b)}) or no roots)")

    x_start = (a + b) / 2
    y_diff = function.diff()
    f_diff = lambdify(x, y_diff, 'numpy')

    x_newton = x_start - f(x_start) / f_diff(x_start)

    x_delta = tol * 2
    iteration = 1
    while abs(f(x_newton)) > tol or x_delta > tol:
        if f(x_newton) == 0:
            return x_newton, iteration

        x_delta = x_newton
        x_newton = x_newton - f(x_newton) / f_diff(x_newton)
        x_delta = abs(x_delta - x_newton)
        iteration += 1

    return x_newton, iteration

def main():
    print(f'Equation is \n y={y}')
    print('#' * 50)
    intervals = get_root_intervals(get_sturm_row(y), interval)
    print(f"\nIntervals with 1 root: {[x for x in intervals]}\n")
    roots = []
    for inter in intervals:
        print(f'\n\t\tCurrent interval is: {inter}')

        print('#' * 50)
        bisect_ans = bisection(y, inter)
        print(f'**** Solving with Bisection method ****\n'
              f"ROOT: {'%.4f' % bisect_ans[0]}\n"
              f'Iteration: {bisect_ans[1]}')

        print('#' * 50)
        secant_ans = secant(y, inter)
        print(f'**** Solving with Secant method ****\n'
              f"ROOT: {'%.4f' % secant_ans[0]}\n"
              f'Iteration: {secant_ans[1]}')

        print('#' * 50)
        newton_ans = newton(y, inter)
        print(f'**** Solving with Newton method ****\n'
              f"ROOT: {'%.4f' % newton_ans[0]}\n"
              f'Iteration: {newton_ans[1]}')

        roots.append(newton_ans[0])

    print('#' * 50)
    correct_roots = np.roots([1, a, b, c])
    print(f'**** Solving with Numpy ****\n'
          f'ROOTS: {correct_roots}\n')

    print(check_accuracy(sorted(list(filter(lambda x: interval[0] <= x <= interval[1], correct_roots))), sorted(roots)))

if __name__ == '__main__':
    main()
