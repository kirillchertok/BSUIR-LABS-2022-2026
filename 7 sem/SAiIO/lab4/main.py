from collections import defaultdict

def longest_path(n, edges, start, end):
    # --- 1. Строим граф ---
    graph = defaultdict(list)
    for u, v, w in edges:
        graph[u].append((v, w))

    # --- 2. DFS + топологическая сортировка ---
    color = [0] * n
    topo_order = []
    has_cycle = False

    def dfs(u):
        nonlocal has_cycle
        color[u] = 1
        for v, _ in graph[u]:
            if color[v] == 0:
                dfs(v)
            elif color[v] == 1:
                has_cycle = True
        color[u] = 2
        topo_order.append(u)

    for i in range(n):
        if color[i] == 0:
            dfs(i)

    if has_cycle:
        print("Граф содержит цикл! Наидлиннейший путь не определён.")
        return None, []

    topo_order.reverse()

    # --- 3. Инициализация динамического программирования ---
    OPT = [-float('inf')] * n
    OPT[start] = 0
    prev = [None] * n

    # --- 4. Вычисляем наидлиннейшие пути по топологическому порядку ---
    for u in topo_order:
        if OPT[u] != -float('inf'):
            for v, w in graph[u]:
                if OPT[v] < OPT[u] + w:
                    OPT[v] = OPT[u] + w
                    prev[v] = u

    # --- 5. Проверка достижимости и восстановление пути ---
    if OPT[end] == -float('inf'):
        return None, []

    path = []
    cur = end
    while cur is not None:
        path.append(cur)
        cur = prev[cur]
    path.reverse()

    return OPT[end], path


if __name__ == "__main__":
    n = 6
    edges = [
        (0, 1, 3),
        (0, 2, 2),
        (1, 3, 4),
        (2, 1, 2),
        (2, 4, 2),
        (3, 4, 1),
        (3, 5, 2),
        (4, 5, 1)
    ]
    s, t = 0, 5

    # edges = [
    #     (0, 1, 1),
    #     (0, 2, 0),
    #     (1, 2, 1),
    #     (1, 3, 0),
    #     (2, 3, 1)
    # ]
    # s, t = 0,3

    # edges = [
    #     (0, 1, 1),
    #     (0, 2, 0),
    #     (1, 2, -2),
    #     (1, 3, 0),
    #     (2, 3, 1)
    # ]
    # s, t = 0,3

    length, path = longest_path(n, edges, s, t)

    if path:
        print(f"Наидлиннейший путь из {s} в {t}: {[p for p in path]}")
        print(f"Длина пути: {length}")
    else:
        print(f"Вершина {t+1} недостижима из {s+1}")
