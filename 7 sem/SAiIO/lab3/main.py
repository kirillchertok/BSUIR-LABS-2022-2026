def task(values, volumes, capacity):
    n = len(values)
    OPT = [[0] * (capacity + 1) for _ in range(n + 1)]
    X = [[0] * (capacity + 1) for _ in range(n + 1)]

    for k in range(1, n + 1):
        for b in range(capacity + 1):
            if volumes[k - 1] <= b:
                without_k = OPT[k - 1][b]
                with_k = OPT[k - 1][b - volumes[k - 1]] + values[k - 1]
                if with_k > without_k:
                    OPT[k][b] = with_k
                    X[k][b] = 1
                else:
                    OPT[k][b] = without_k
            else:
                OPT[k][b] = OPT[k - 1][b]

    print("Матрица OPT:")
    for row in OPT[1:]:
        print(row)
    print("\nМатрица X:")
    for row in X[1:]:
        print(row)

    max_value = OPT[n][capacity]
    selected = [0] * n
    b = capacity
    for k in range(n, 0, -1):
        if X[k][b] == 1:
            selected[k - 1] = 1
            b -= volumes[k - 1]

    return max_value, selected


if __name__ == "__main__":
    values = [3, 4, 5]
    volumes = [2, 3, 4]
    capacity = 7

    max_val, chosen = task(values, volumes, capacity)
    print(f"\nМаксимальная ценность: {max_val}")
    print(f"Выбранные предметы: {chosen}")