from collections import deque
from typing import List, Tuple, Set, Dict


class BipartiteMatching:
    def __init__(self, V1: List[str], V2: List[str], edges: List[Tuple[str, str]]):
        """
        V1, V2 — списки вершин первой и второй доли
        edges — список неориентированных рёбер (u, v) где u∈V1, v∈V2
        """
        self.V1 = list(V1)
        self.V2 = list(V2)
        self.s = "_s_"
        self.t = "_t_"

        # directed adjacency for G*
        # adjacency[u] is set of vertices w с дугой u->w
        self.adj: Dict[str, Set[str]] = {}
        self._init_graph(edges)

    def _init_graph(self, edges: List[Tuple[str, str]]):
        """Строим начальный ориентированный G* (включая s и t)."""
        # инициализация вершин
        for v in self.V1 + self.V2 + [self.s, self.t]:
            self.adj.setdefault(v, set())

        # ориентируем рёбра из V1 -> V2
        for (u, v) in edges:
            if u not in self.V1 or v not in self.V2:
                raise ValueError(f"Edge {(u, v)} must be u in V1 and v in V2")
            self.adj[u].add(v)

        # добавляем дуги от s ко всем вершинам V1 и от всех V2 к t
        for u in self.V1:
            self.adj[self.s].add(u)
        for v in self.V2:
            self.adj[v].add(self.t)

    def _bfs_find_path(self) -> List[str] or None:
        """Находит любой s->t путь в текущем ориентированном графе (BFS). Возвращает список вершин пути или None."""
        parent = {self.s: None}
        q = deque([self.s])
        while q:
            u = q.popleft()
            for w in self.adj.get(u, []):
                if w not in parent:
                    parent[w] = u
                    if w == self.t:
                        # восстанавливаем путь
                        path = []
                        cur = self.t
                        while cur is not None:
                            path.append(cur)
                            cur = parent[cur]
                        path.reverse()
                        return path
                    q.append(w)
        return None

    def _augment_along_path(self, path: List[str]):
        """
        Корректируем G* по правилу из задания:
        - удаляем первую и последнюю дуги пути (s->first и last->t)
        - у всех промежуточных дуг меняем ориентацию
        """
        if len(path) < 3:
            # path length minimal: s -> u -> t (len=3)
            return

        # дуги пути: (path[i], path[i+1])
        # удаляем первую (s->path[1]) и последнюю (path[-2]->t)
        u_first = path[1]
        u_last = path[-2]
        # удаляем s->u_first и u_last->t
        self.adj[self.s].discard(u_first)
        self.adj[u_last].discard(self.t)

        # для промежуточных дуг (i from 1 to len(path)-3), т.е. все дуги кроме краёв:
        # у них меняем ориентацию: remove (a->b), add (b->a)
        # пример: s,u1,v1,u2,v2,...,uk,t
        for i in range(1, len(path) - 2):
            a = path[i]
            b = path[i + 1]
            # убираем a->b и добавляем b->a
            # (на случай, если таких дуг нет — безопасно)
            if b in self.adj.get(a, set()):
                self.adj[a].discard(b)
                self.adj.setdefault(b, set()).add(a)
            else:
                # на практике этот блок лишний — путь гарантированно содержит дугу a->b
                pass

    def max_matching(self) -> List[Tuple[str, str]]:
        """
        Выполняет алгоритм и возвращает список пар (u,v) — максимальноe паросочетание,
        где u ∈ V1, v ∈ V2.
        """
        while True:
            path = self._bfs_find_path()
            if path is None:
                break
            # применяем корректировку по найденному пути
            self._augment_along_path(path)

        # в результирующем G* паросочетание — это все дуги v->u где v∈V2, u∈V1
        matching = []
        for v in self.V2:
            for u in self.adj.get(v, []):
                if u in self.V1:
                    matching.append((u, v))
        return matching

    # вспомогательная: показать текущий adjacency (для отладки)
    def dump_adj(self):
        for u in sorted(self.adj):
            if self.adj[u]:
                print(f"{u} -> {sorted(self.adj[u])}")
