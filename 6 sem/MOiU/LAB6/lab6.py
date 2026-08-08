import numpy as np

def delta_check(delta: np.ndarray) -> int:
    """Проверяет вектор delta на наличие отрицательных компонент.
    Возвращает индекс первой отрицательной компоненты или -1, если таких нет."""
    for j in range(delta.shape[0]):
        if delta[j, 0] < 0:
            return j
    return -1

def compute_cx_u_deltax(A: np.ndarray, c: np.ndarray, x: np.ndarray, D: np.ndarray, J: list) -> tuple:
    """Шаг 1: Вычисление c(x), u(x) и Δ(x)."""
    A_B = A[:, J]
    c_x = c + D @ x
    c_B = c_x[J, :]
    u_x = -np.linalg.solve(A_B.T, c_B)
    delta_x = (u_x.T @ A + c_x.T).T
    return delta_x

def compute_direction(A: np.ndarray, D: np.ndarray, Js: list, j_0: int) -> np.ndarray:
    """Шаг 4: Вычисление ℓ."""
    Ds = D[np.ix_(Js, Js)]
    A_Bs = A[:, Js]
    H = np.block([[Ds, A_Bs.T], [A_Bs, np.zeros((A.shape[0], A.shape[0]))]])
    H_inv = np.linalg.inv(H)
    bs = np.vstack([D[Js, j_0:j_0+1], A[:, j_0:j_0+1]])
    x_temp = -H_inv @ bs
    
    l = np.zeros((A.shape[1], 1))
    l[j_0, 0] = 1
    l[Js, 0] = x_temp[:len(Js), 0]
    return l

def compute_theta(delta_x: np.ndarray, l: np.ndarray, D: np.ndarray, x: np.ndarray, Js: list, j_0: int) -> tuple:
    """Шаг 5: Вычисление θ."""
    sigma = (l.T @ D @ l).item()
    theta_j0 = np.inf if sigma <= 0 else abs(delta_x[j_0, 0]) / sigma
    
    mask = (l[Js, 0] < 0).flatten()
    theta_js = np.where(mask, -x[Js, 0] / l[Js, 0], np.inf)
    
    tetta0 = min(theta_j0, *theta_js)
    if np.isinf(tetta0):
        raise ValueError('Функция не ограничена снизу на множестве допустимых планов')
    
    all_thetas = np.full(x.shape[0], np.inf)
    all_thetas[j_0] = theta_j0
    all_thetas[Js] = theta_js
    js = np.argmin(all_thetas)
    
    return tetta0, js

def update_support(J: list, Js: list, js: int, j_0: int, A: np.ndarray, A_B: np.ndarray):
    """Шаг 6: Обновление опорных множеств."""
    if js == j_0:
        if js not in Js:
            Js.append(js)
    elif js in Js and js not in J:
        Js.remove(js)
    elif js in J:
        found = False
        for j_plus in (j for j in Js if j not in J):
            if np.abs(np.linalg.solve(A_B.T, A[:, j_plus:j_plus+1])[J.index(js), 0]) > 1e-8:
                Js[Js.index(js)] = j_plus
                J.remove(js)
                found = True
                break
        if not found:
            j_new = j_0
            J[J.index(js)] = j_new
            Js[Js.index(js)] = j_new

def quadratic_prog(A: np.ndarray, c: np.ndarray, x: np.ndarray, J: list, Js: list, D: np.ndarray) -> np.ndarray:
    """Основная функция метода квадратичного программирования."""
    J = [i - 1 for i in J]
    Js = [i - 1 for i in Js]
    
    while True:
        # Шаг 1: Вычисление векторов
        delta_x = compute_cx_u_deltax(A, c, x, D, J)
        
        # Шаг 2: Проверка оптимальности
        j_0 = delta_check(delta_x)
        if j_0 == -1:
            return x
        
        # Шаг 4: Вычисление направления
        l = compute_direction(A, D, Js, j_0)
        
        # Шаг 5: Вычисление шага
        tetta0, js = compute_theta(delta_x, l, D, x, Js, j_0)
        
        # Шаг 6: Обновление плана и опор
        x += tetta0 * l
        # update_support(J, Js, js, j_0, A, A[:, J])
        return x

def main():
    A = np.array([[1, 0, 2, 1],
                 [0, 1, -1, 2]])
    c = np.array([-8, -6, -4, -6]).reshape(-1, 1)
    x = np.array([2., 3., 0., 0.]).reshape(-1, 1)
    J = [1, 2]
    Js = [1, 2]
    D = np.array([[2, 1, 1, 0],
                 [1, 1, 0, 0],
                 [1, 0, 1, 0],
                 [0, 0, 0, 0]])

    print("Полученный план:")
    print(quadratic_prog(A, c, x, J, Js, D))

if __name__ == '__main__':
    main()