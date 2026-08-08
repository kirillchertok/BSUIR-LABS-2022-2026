from collections import deque
from typing import List, Tuple, Set, Dict


class BipartiteMatching:
    def __init__(self, V1: List[str], V2: List[str], edges: List[Tuple[str, str]]):
        self.V1 = list(V1)
        self.V2 = list(V2)
        self.s = "_s_"
        self.t = "_t_"

        self.adj: Dict[str, Set[str]] = {}
        self.init_graph(edges)

    def init_graph(self, edges: List[Tuple[str, str]]):
        for v in self.V1 + self.V2 + [self.s, self.t]:
            self.adj.setdefault(v, set())

        for (u, v) in edges:
            if u not in self.V1 or v not in self.V2:
                raise ValueError(f"Edge {(u, v)} must be u in V1 and v in V2")
            self.adj[u].add(v)

        for u in self.V1:
            self.adj[self.s].add(u)
        for v in self.V2:
            self.adj[v].add(self.t)

    def bfs_find_path(self):
        parent = {self.s: None}
        q = deque([self.s])
        while q:
            u = q.popleft()
            for w in self.adj.get(u, []):
                if w not in parent:
                    parent[w] = u
                    if w == self.t:
                        path = []
                        cur = self.t
                        while cur is not None:
                            path.append(cur)
                            cur = parent[cur]
                        path.reverse()
                        return path
                    q.append(w)
        return None

    def augment_along_path(self, path: List[str]):
        if len(path) < 3:
            return

        u_first = path[1]
        u_last = path[-2]

        self.adj[self.s].discard(u_first)
        self.adj[u_last].discard(self.t)

        for i in range(1, len(path) - 2):
            a = path[i]
            b = path[i + 1]
            if b in self.adj.get(a, set()):
                self.adj[a].discard(b)
                self.adj.setdefault(b, set()).add(a)
            else:
                pass

    def max_matching(self) -> List[Tuple[str, str]]:
        while True:
            path = self.bfs_find_path()
            if path is None:
                break
            self.augment_along_path(path)

        matching = []
        for v in self.V2:
            for u in self.adj.get(v, []):
                if u in self.V1:
                    matching.append((u, v))
        return matching

    def dump_adj(self):
        for u in sorted(self.adj):
            if self.adj[u]:
                print(f"{u} -> {sorted(self.adj[u])}")

if __name__ == "__main__":
    V1 = ["a", "b", "c"]
    V2 = ["x", "y", "z"]
    
    edges = [
        ("a", "x"),
        ("b", "x"),
        ("b", "y"),
        ("c", "y"),
        ("c", "z"),
        ("c", "x")
    ]

    matcher = BipartiteMatching(V1, V2, edges)

    print("Начальный G* (adj):")
    matcher.dump_adj()
    matching = matcher.max_matching()
    print("\nМаксимальное паросочетание:", matching)
