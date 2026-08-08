from collections import deque, defaultdict

class FordFulkersonMethodic:
    def __init__(self, V, edges, s, t):
        self.V = V
        self.s = s
        self.t = t
        self.c = defaultdict(float)
        self.A = set()
        for (u, v, cap) in edges:
            self.c[(u, v)] = cap
            self.A.add((u, v))
            if (v, u) not in self.c:
                self.c[(v, u)] = 0.0
                self.A.add((v, u))
        self.f = {}
        for a in self.A:
            self.f[a] = 0.0

    def bar(self, a):
        u, v = a
        return (v, u)

    def build_residual(self):
        cf = {}
        for a in self.A:
            cf[a] = self.c[a] - self.f[a] + self.f[self.bar(a)]
            if cf[a] < 0:
                cf[a] = 0.0
        return cf

    def labeling_method(self, cf):
        q = deque()
        label = {v: None for v in self.V}
        X = set()
        label[self.s] = ("start", None)
        q.append(self.s)
        X.add(self.s)
        while q:
            v = q.popleft()
            for u in self.V:
                a = (v, u)
                if a in cf and cf[a] > 0 and label[u] is None:
                    label[u] = (v, a)
                    X.add(u)
                    q.append(u)
        return label, X

    def restore_path(self, label):
        if label[self.t] is None:
            return None
        P = []
        cur = self.t
        while cur != self.s:
            pred, edge = label[cur]
            P.append(edge)
            cur = pred
        P.reverse()
        return P

    def compute_theta(self, cf, P):
        return min(cf[a] for a in P)

    def apply_path_update_methodic(self, P, theta):
        fP = {a: 0.0 for a in self.A}
        for a in P:
            fP[a] = theta
        f_new = {}
        for a in self.A:
            abar = self.bar(a)
            val = self.f[a] - self.f[abar] + fP[a] - fP[abar]
            if val < 0:
                val = 0.0
            f_new[a] = val
        self.f = f_new

    def max_flow(self):
        while True:
            cf = self.build_residual()
            label, X = self.labeling_method(cf)
            if label[self.t] is None:
                break
            P = self.restore_path(label)
            theta = self.compute_theta(cf, P)
            self.apply_path_update_methodic(P, theta)
        flow_value = sum(self.f[(self.s, v)] for v in self.V if (self.s, v) in self.A)
        return flow_value, dict(self.f)


if __name__ == "__main__":
    V = ["s", "a", "b", "t"]
    edges = [
        ("s", "a", 3.0),
        ("s", "b", 2.0),
        ("a", "t", 1.0),
        ("a", "b", 2.0),
        ("b", "t", 2.0),
    ]
    ff = FordFulkersonMethodic(V, edges, "s", "t")
    value, flows = ff.max_flow()

    print("Мощность потока:", value)
    print("Поток:")
    for a in sorted(flows):
        if ff.c[a] > 0:
            print(a, flows[a])
