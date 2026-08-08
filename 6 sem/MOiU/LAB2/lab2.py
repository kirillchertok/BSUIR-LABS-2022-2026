import numpy
import lab1 as lab1

# Исходные данные задачи
A = numpy.array([[-1, 1, 1, 0, 0], [1, 0, 0, 1, 0], [0, 1, 0, 0, 1]])  # Матрица коэффициентов ограничений
C_with_T = numpy.array([1, 1, 0, 0, 0])  # Вектор коэффициентов целевой функции
X_with_T = numpy.array([0, 0, 1, 3, 2])  # Начальный план (значения переменных)
B = numpy.array([2, 3, 4])  # Начальные базисные индексы (x3, x4, x5)
# A = numpy.array([[1, -1]])
# C_with_T = numpy.array([1, 0])
# X_with_T = numpy.array([1, 0,])
# B = numpy.array([1])

# Инициализация переменных
A_B = numpy.zeros((B.size, B.size))  # Базисная матрица
A_B_INV = numpy.zeros((B.size, B.size))  # Обратная базисная матрица
C_T_B = numpy.zeros(B.size)  # Вектор коэффициентов целевой функции для базисных переменных
U_T = numpy.zeros(C_T_B.size)  # Вектор потенциалов
TRIANGLE_T = numpy.zeros(C_with_T.size)  # Вектор оценок
j_0 = 0  # Индекс первой отрицательной компоненты в векторе оценок
z = numpy.zeros(len(A))  # Вектор z для вычисления theta
TETHA = numpy.zeros(len(z))  # Вектор theta для определения минимального значения
TETHA_MIN_INDEX = 0  # Индекс минимального theta
TETHA_MIN = 0  # Минимальное значение theta

def main():
    iteration = 0
    while 1:
        print()
        print('----------------ИТЕРАЦИЯ ', iteration + 1)

        # ШАГ 1. Строим базисную матрицу A_B и находим её обратную матрицу A_B_INV.
        # Базисная матрица A_B состоит из столбцов матрицы A, соответствующих базисным индексам B.
        # Обратная матрица A_B_INV необходима для вычисления вектора потенциалов и вектора z.
        print('----------------ШАГ 1: Построение базисной матрицы A_B и нахождение обратной матрицы A_B_INV')
        for index in range(len(A)):
            for jindex in range(len(A)):
                A_B[index][jindex] = A[index][B[jindex]]
        print('A_B =\n', A_B)

        # if numpy.linalg.det(A_B) == 0:
        #     print("Базисная матрица вырождена. Целевой функционал не ограничен сверху.")
        #     return

        # На первой итерации обратная матрица вычисляется напрямую.
        # На последующих итерациях используется метод обновления обратной матрицы.
        if iteration == 0:
            A_B_INV = numpy.linalg.inv(A_B)
        else:
            tmp = numpy.zeros(B.size)
            for index in range(0, B.size):
                tmp[index] = A_B[index][TETHA_MIN_INDEX]
            try:
                A_B_INV = lab1.compute_inverse_with_column_replacement(A_B_INV, tmp, TETHA_MIN_INDEX)
            except ValueError as e:
                print("Завершение алгоритма по причине: ", e)
                print("Поледний полученный план: ", B)
                return
        print('A_B_INV =\n', A_B_INV)

        # ШАГ 2. Формируем вектор C_T_B — вектор коэффициентов целевой функции для базисных переменных.
        # Этот вектор состоит из компонент вектора C_with_T, соответствующих базисным индексам B.
        print('----------------ШАГ 2: Формирование вектора C_T_B')
        for index in range(B.size):
            C_T_B[index] = C_with_T[B[index]]
        print('C_T_B =\n', C_T_B)

        # ШАГ 3. Находим вектор потенциалов U_T = C_T_B * A_B_INV.
        # Вектор потенциалов U_T показывает, как изменится значение целевой функции при изменении правых частей ограничений.
        print('----------------ШАГ 3: Вычисление вектора потенциалов U_T')
        U_T = numpy.dot(C_T_B, A_B_INV)
        print('U_T =\n', U_T)

        # ШАГ 4. Находим вектор оценок TRIANGLE_T = U_T * A - C_with_T.
        # Вектор оценок показывает, как изменится значение целевой функции при увеличении/уменьшении небазисных переменных на единицу.
        # Если все компоненты TRIANGLE_T неотрицательны, текущий план оптимален.
        print('----------------ШАГ 4: Вычисление вектора оценок TRIANGLE_T')
        TRIANGLE_T = numpy.subtract(numpy.dot(U_T, A), C_with_T)
        print('TRIANGLE_T =\n', TRIANGLE_T)

        # ШАГ 5. Проверяем условие оптимальности текущего плана.
        # Если все компоненты TRIANGLE_T неотрицательны, текущий план оптимален, и алгоритм завершает работу.
        print('----------------ШАГ 5: Проверка условия оптимальности')
        counter_tmp = 0
        for index in range(0, TRIANGLE_T.size):
            if TRIANGLE_T[index] < 0:
                j_0 = index  # Индекс первой отрицательной компоненты
                break
            else:
                counter_tmp += 1

            if counter_tmp == len(TRIANGLE_T):
                print('ЭТО ОПТИМАЛЬНЫЙ ПЛАН : ', X_with_T)
                return
        print('j_0 = ', j_0)

        # ШАГ 6. Вычисляем вектор z = A_B_INV * A_j0, где A_j0 — столбец матрицы A, соответствующий индексу j_0.
        # Вектор z показывает, как изменятся базисные переменные при увеличении небазисной переменной x_j0 на единицу.
        print('----------------ШАГ 6: Вычисление вектора z')
        tmp = numpy.zeros(len(A))
        for index in range(0, len(A)):
            tmp[index] = A[index][j_0]
        z = numpy.dot(A_B_INV, tmp)
        print('z = ', z)

        # if all(zi <= 0 for zi in z):
        #     print("Целевой функционал задачи не ограничен сверху на множестве допустимых планов")
        #     return

        # ШАГ 7. Вычисляем вектор TETHA, который показывает, насколько можно увеличить небазисную переменную x_j0,
        # чтобы базисные переменные оставались неотрицательными.
        # Если z_i > 0, то theta_i = x_B[i] / z_i, иначе theta_i = бесконечность.
        print('----------------ШАГ 7: Вычисление вектора TETHA')
        for index in range(0, len(z)):
            if z[index] > 0:
                TETHA[index] = X_with_T[B[index]] / z[index]
                TETHA_MIN_INDEX = index
                TETHA_MIN = X_with_T[B[index]] / z[index]
            else:
                TETHA[index] = 9223372036854775807  # Бесконечность
        print("TETHA = ", TETHA)

        # Если все theta_i = бесконечность, целевой функционал не ограничен сверху.
        if min(TETHA) == 9223372036854775807:
            print("Целевой функционал задачи не ограничен сверху на множестве допустимых планов")
            return
        print("TETHA_MIN = ", TETHA_MIN)

        # ШАГ 8. Обновляем базисные индексы и план.
        # В базис вводится переменная x_j0, а из базиса выводится переменная, соответствующая минимальному theta.
        print('----------------ШАГ 8: Обновление базисных индексов и плана')
        B[TETHA_MIN_INDEX] = j_0

        # Обновляем значения переменных плана X_with_T.
        for index in range(0, len(B)):
            if index == TETHA_MIN_INDEX:
                X_with_T[B[index]] = TETHA_MIN
            else:
                X_with_T[B[index]] = X_with_T[B[index]] - (TETHA_MIN * z[index])

        # Обнуляем небазисные переменные.
        for index in range(0, len(X_with_T)):
            if index not in B:
                X_with_T[index] = 0

        print('НОВЫЕ X(транспонированное) : ', X_with_T)

        print('----------------ИТЕРАЦИЯ', iteration + 1)
        print()
        iteration += 1


if __name__ == '__main__':
    main()