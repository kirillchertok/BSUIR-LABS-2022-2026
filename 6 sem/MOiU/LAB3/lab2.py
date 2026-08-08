import numpy
import lab1 as lab1

def simplex_method(A, C_with_T, X_with_T, B):
    A_B = numpy.zeros((B.size, B.size))
    A_B_INV = numpy.zeros((B.size, B.size))
    C_T_B = numpy.zeros(B.size)
    U_T = numpy.zeros(C_T_B.size)
    TRIANGLE_T = numpy.zeros(C_with_T.size)
    j_0 = 0
    z = numpy.zeros(len(A))
    TETHA = numpy.zeros(len(z))
    TETHA_MIN_INDEX = 0
    TETHA_MIN = 0

    iteration = 0
    while True:
        for index in range(len(A)):
            for jindex in range(len(A)):
                A_B[index][jindex] = A[index][B[jindex]]

        if iteration == 0:
            A_B_INV = numpy.linalg.inv(A_B)
        else:
            tmp = numpy.zeros(B.size)
            for index in range(0, B.size):
                tmp[index] = A_B[index][TETHA_MIN_INDEX]
            try:
                A_B_INV = numpy.linalg.inv(A_B)
            except ValueError as e:
                print("Завершение алгоритма по причине: ", e)
                print("Поледний полученный план: ", B)
                return [None], [None]
            
        for index in range(B.size):
            C_T_B[index] = C_with_T[B[index]]

        U_T = numpy.dot(C_T_B, A_B_INV)

        TRIANGLE_T = numpy.subtract(numpy.dot(U_T, A), C_with_T)

        counter_tmp = 0
        for index in range(0, TRIANGLE_T.size):
            if TRIANGLE_T[index] < 0:
                j_0 = index
                break
            else:
                counter_tmp += 1

            if counter_tmp == len(TRIANGLE_T):
                for index in range(0, len(B)):
                    B[index] += 1
                return X_with_T, B

        tmp = numpy.zeros(len(A))
        for index in range(0, len(A)):
            tmp[index] = A[index][j_0]

        z = numpy.dot(A_B_INV, tmp)

        for index in range(0, len(z)):
            if z[index] > 0:
                TETHA[index] = X_with_T[B[index]] / z[index]
            else:
                TETHA[index] = 9223372036854775807

        if min(TETHA) == 9223372036854775807:
            print("Целевой функционал задачи не ограничен сверху на множестве допустимых планов")
            return [None], [None]


        TETHA_MIN = numpy.min(TETHA)
        TETHA_MIN_INDEX = numpy.argmin(TETHA)

        B[TETHA_MIN_INDEX] = j_0

        for index in range(0, len(B)):
            if index == TETHA_MIN_INDEX:
                X_with_T[B[index]] = TETHA_MIN
            else:
                X_with_T[B[index]] = X_with_T[B[index]] - (TETHA_MIN * z[index])

        for index in range(0, len(X_with_T)):
            if index not in B:
                X_with_T[index] = 0
        iteration += 1

def main():
    A = numpy.array([[-1, 1, 1, 0, 0], [1, 0, 0, 1, 0], [0, 1, 0, 0, 1]])
    C_with_T = numpy.array([1, 1, 0, 0, 0])
    X_with_T = numpy.array([0, 0, 1, 3, 2])
    B = numpy.array([2, 3, 4])
    # A = numpy.array([[1, 1, 1, 1, 0], [2, 2, 2, 0, 1]])
    # C_with_T = numpy.array([0, 0, 0, -1, -1])
    # X_with_T = numpy.array([0, 0, 0, 0, 0])
    # B = numpy.array([3, 4])
    # A_B_INV = lab1.compute_inverse_with_column_replacement(A_B, tmp, TETHA_MIN_INDEX - 1)
    print(simplex_method(A, C_with_T, X_with_T, B))



if __name__ == '__main__':
    main()