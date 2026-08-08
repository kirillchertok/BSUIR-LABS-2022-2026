import copy
import numpy as np


def marker(B_marked: dict, index: tuple):
    """
    Рекурсивно помечает клетки в базисном решении для нахождения цикла пересчета.

    Args:
        B_marked: словарь с пометками клеток (True/False/None)
        index: координаты текущей клетки (i,j)
    """
    value = not B_marked[index]  # Инвертируем значение текущей клетки
    print(f"Маркируем клетку {index} значением {value}")

    # Проходим по всем клеткам базиса
    for i, j in B_marked.keys():
        # Если совпадает строка с текущей клеткой
        if index[0] == i:
            if B_marked[(i, j)] is None:  # Если клетка еще не помечена
                B_marked[(i, j)] = value
                print(f"  Помечаем клетку ({i},{j}) в строке {i} значением {value}")
                marker(B_marked, (i, j))  # Рекурсивно продолжаем маркировку

        # Если совпадает столбец с текущей клеткой
        if index[1] == j:
            if B_marked[(i, j)] is None:  # Если клетка еще не помечена
                B_marked[(i, j)] = value
                print(f"  Помечаем клетку ({i},{j}) в столбце {j} значением {value}")
                marker(B_marked, (i, j))  # Рекурсивно продолжаем маркировку


def potential_method(a: list, b: list, c: np.matrix) -> np.matrix:
    """
    Решает транспортную задачу методом потенциалов.

    Args:
        a: запасы поставщиков (список)
        b: потребности потребителей (список)
        c: матрица стоимостей перевозок

    Returns:
        Оптимальный план перевозок (матрица)
    """

    # Проверка размерностей
    if c.shape[1] != len(b) or c.shape[0] != len(b):
        raise AttributeError("wrong attribute sizes")

    print("\n=== НАЧАЛО РАБОТЫ АЛГОРИТМА ===")
    print(f"Исходные запасы: {a}")
    print(f"Исходные потребности: {b}")
    print("Матрица стоимостей:")
    print(c)

    # Балансировка задачи (если сумма запасов не равна сумме потребностей)
    if (diff := sum(a) - sum(b)) > 0:
        print(f"\nСумма запасов ({sum(a)}) > суммы потребностей ({sum(b)}), добавляем фиктивного потребителя")
        b.append(diff)
        c = np.append(c, [[0] * c.shape[0]], axis=1)
        print("Новые потребности:", b)
        print("Новая матрица стоимостей:")
        print(c)
    elif diff < 0:
        print(f"\nСумма запасов ({sum(a)}) < суммы потребностей ({sum(b)}), добавляем фиктивного поставщика")
        a.append(-diff)
        c = np.append(c, [[0] * c.shape[1]], axis=0)
        print("Новые запасы:", a)
        print("Новая матрица стоимостей:")
        print(c)

    # Построение начального опорного плана методом северо-западного угла
    x = np.zeros((len(a), len(b)))
    B = []  # Список базисных клеток
    i = 0
    j = 0

    print("\n=== ПОСТРОЕНИЕ НАЧАЛЬНОГО ОПОРНОГО ПЛАНА ===")
    while i < len(a) and j < len(b):
        m = min([a[i], b[j]])
        x[i, j] = m
        B.append((i, j))
        print(f"Распределяем {m} единиц из пункта {i} в пункт {j}")

        a[i] -= m
        b[j] -= m

        if a[i] == 0 and i < len(a) - 1:
            i += 1
            print(f"Запасы поставщика {i - 1} исчерпаны, переходим к поставщику {i}")
        elif b[j] == 0:
            j += 1
            print(f"Потребности потребителя {j - 1} удовлетворены, переходим к потребителю {j}")

    print("\nНачальный опорный план:")
    print(x)
    print("Базисные клетки:", B)

    # Основной цикл метода потенциалов
    iteration = 1
    while True:
        print(f"\n=== ИТЕРАЦИЯ {iteration} ===")
        iteration += 1

        # Решение системы уравнений для нахождения потенциалов
        a_vals = []
        b_vals = []
        for i, j in B:
            u_vals = [0] * len(a)
            v_vals = [0] * len(b)
            u_vals[i] = 1
            v_vals[j] = 1
            a_vals.append(u_vals + v_vals)
            b_vals.append(c[i, j])

        # Добавляем условие u0 = 0 для однозначности решения
        u_vals = [0] * (len(a) + len(b))
        u_vals[0] = 1
        a_vals.append(u_vals)
        b_vals.append(0)
        

        print("\nСистема уравнений для потенциалов:")
        for eq, res in zip(a_vals, b_vals):
            print(f"{eq} | {res}")

        sol = np.linalg.solve(a_vals, b_vals)
        u = sol[:len(a)]
        v = sol[len(b):]

        print("\nНайденные потенциалы:")
        print("u (потенциалы поставщиков):", u)
        print("v (потенциалы потребителей):", v)

        # Проверка оптимальности (поиск клетки с положительной оценкой)
        j0 = None
        print("\nПроверка оптимальности:")
        for i in range(c.shape[0]):
            for j in range(c.shape[1]):
                if (i, j) not in B:
                    delta = u[i] + v[j] - c[i, j]
                    print(
                        f"Оценка для клетки ({i},{j}): u[{i}] + v[{j}] - c[{i},{j}] = {u[i]} + {v[j]} - {c[i, j]} = {delta}")
                    if delta > 0:
                        j0 = (i, j)
                        print(f"  Найдена неоптимальная клетка: {j0}")
                        break
            if j0 is not None:
                break

        # Если все оценки неположительные - решение оптимально
        if j0 is None:
            print("\nВсе оценки неположительные - решение оптимально!")
            return x

        print(f"\nДобавляем клетку {j0} в базис")
        B.append(j0)
        B = sorted(B)

        # Построение цикла пересчета
        print("\nПостроение цикла пересчета:")
        B_copy = copy.deepcopy(B)

        # Удаляем клетки, которые не входят в цикл (имеют только одну связь)
        changed = True
        while changed:
            changed = False

            # Удаление по строкам
            for i in range(x.shape[0]):
                counter = 0
                for j in range(x.shape[1]):
                    if (i, j) in B_copy:
                        counter += 1
                if counter <= 1:
                    for j in range(x.shape[1]):
                        if (i, j) in B_copy:
                            print(f"Удаляем клетку ({i},{j}) - единственная в строке {i}")
                            B_copy.remove((i, j))
                            changed = True

            # Удаление по столбцам
            for j in range(x.shape[1]):
                counter = 0
                for i in range(x.shape[0]):
                    if (i, j) in B_copy:
                        counter += 1
                if counter <= 1:
                    for i in range(x.shape[0]):
                        if (i, j) in B_copy:
                            print(f"Удаляем клетку ({i},{j}) - единственная в столбце {j}")
                            B_copy.remove((i, j))
                            changed = True

        print("Оставшиеся клетки цикла:", B_copy)

        # Маркировка клеток цикла
        B_marked = {item: None for item in B_copy}
        B_marked[j0] = True
        print("\nНачало маркировки клеток цикла:")
        marker(B_marked, j0)

        print("\nРезультаты маркировки:")
        for cell, mark in B_marked.items():
            print(f"Клетка {cell}: {'+' if mark else '-'}")

        # Находим минимальное значение в "-" клетках
        min_minus_x = np.inf
        minus_cells = []
        for i in range(x.shape[0]):
            for j in range(x.shape[1]):
                if (i, j) in B_marked and not B_marked[(i, j)]:
                    minus_cells.append((i, j))
                    if x[i, j] < min_minus_x:
                        min_minus_x = x[i, j]

        print(f"\nМинимальное значение в '-' клетках {minus_cells}: {min_minus_x}")

        # Перераспределение поставок по циклу
        print("\nПерераспределение поставок:")
        for (i, j) in B_marked.keys():
            if B_marked[(i, j)]:
                x[i, j] += min_minus_x
                print(f"Клетка ({i},{j}): увеличиваем на {min_minus_x} -> {x[i, j]}")
            else:
                x[i, j] -= min_minus_x
                print(f"Клетка ({i},{j}): уменьшаем на {min_minus_x} -> {x[i, j]}")

        

        # Удаление клетки с нулевой поставкой из базиса
        for i, j in B:
            if x[i, j] == 0 and (i, j) in B_marked and not B_marked.get((i, j), True):
                print(f"\nУдаляем клетку ({i},{j}) из базиса (поставка = 0)")
                B.remove((i, j))
                break

        print("\nНовый план перевозок:")
        print(x)
        print("Новый базис:", B)


if __name__ == "__main__":
    # Исходные данные
    a = np.array([100, 300, 300], float)  # Запасы поставщиков
    b = np.array([300, 200, 200], float)  # Потребности потребителей
    c = np.array([[8, 4, 1],  # Матрица стоимостей
                  [8, 4, 3],
                  [9, 7, 5]], float)
    # a = np.array([0, 0, 0], float)  # Запасы поставщиков
    # b = np.array([0, 0, 0], float)  # Потребности потребителей
    # c = np.array([[0, 0, 0],  # Матрица стоимостей
    #               [0, 0, 0],
    #               [0, 0, 0]], float)

    print("=== РЕШЕНИЕ ТРАНСПОРТНОЙ ЗАДАЧИ ===")
    print("Исходные данные:")
    print("Запасы (a):", a)
    print("Потребности (b):", b)
    print("Матрица стоимостей (c):")
    print(c)

    # Решение задачи
    result = potential_method(a, b, c)

    print("\n=== ОКОНЧАТЕЛЬНЫЙ РЕЗУЛЬТАТ ===")
    print("Оптимальный план перевозок:")
    print(result)
    print("Суммарные затраты:", np.sum(result * c))

