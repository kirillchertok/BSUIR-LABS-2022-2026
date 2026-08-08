import React, { useEffect, useState } from "react";
import { Link } from "react-router-dom";
import api from "../api/api";

export default function ProfilePage() {
  const [loading, setLoading] = useState(true);
  const [user, setUser] = useState<any>(null);
  const [profile, setProfile] = useState<any>(null);
  const [isArtist, setIsArtist] = useState(false);
  const [isAdmin, setIsAdmin] = useState(false);
  const [balance, setBalance] = useState<string | null>(null);
  const [transactions, setTransactions] = useState<any[]>([]);
  const [music, setMusic] = useState<any>(null);
  const [adminLogs, setAdminLogs] = useState<any[]>([]);
  const [adminUsers, setAdminUsers] = useState<any[]>([]);
  const [followedArtists, setFollowedArtists] = useState<any[]>([]);
  const [form, setForm] = useState({
    display_name: "",
    bio: "",
    country: "",
    birthdate: "",
  });
  const [msg, setMsg] = useState<string | null>(null);

  useEffect(() => {
    let mounted = true;
    async function load() {
      try {
        const r = await api.get("/users/me");
        if (!mounted) return;
        setUser(r.data.user);
        setProfile(r.data.profile);
        setIsArtist(!!r.data.is_artist);
        setBalance(r.data.balance);
        // attach playlist tracks if we have playlists (for listeners)
        if (r.data.music && Array.isArray(r.data.music.playlists)) {
          const pls = r.data.music.playlists;
          const detailed = await Promise.all(
            pls.map(async (p: any) => {
              try {
                const d = await api.get(`/playlists/${p.playlist_id}`);
                return { ...p, tracks: d.data.tracks || [] };
              } catch (e) {
                return { ...p, tracks: [] };
              }
            })
          );
          setMusic({ ...r.data.music, playlists: detailed });
        } else {
          setMusic(r.data.music || null);
        }
        setForm({
          display_name: r.data.user.display_name || "",
          bio: r.data.profile?.bio || "",
          country: r.data.profile?.country || "",
          birthdate: r.data.profile?.birthdate || "",
        });
        // load transactions after we have the user
        loadTransactions();
        // load followed artists
        api
          .get("/artists/following/list")
          .then((rr) => setFollowedArtists(rr.data))
          .catch(() => setFollowedArtists([]));
        // admin-specific: load logs and users
        const roles: string[] = r.data.roles || [];
        const isAdm = roles.some((n) => n && n.toLowerCase().includes("admin"));
        setIsAdmin(isAdm);
        if (isAdm) {
          loadAdminLogs();
          loadAdminUsers();
        }
      } catch (e) {
        setUser(null);
      } finally {
        if (mounted) setLoading(false);
      }
    }
    load();
    return () => {
      mounted = false;
    };
  }, []);

  async function save(e: React.FormEvent) {
    e.preventDefault();
    setMsg(null);
    try {
      const r = await api.put("/users/me", form);
      setUser(r.data.user);
      setProfile(r.data.profile);
      setBalance(r.data.balance);
      setMsg("Saved");
      // refresh transactions as balance may change
      loadTransactions();
    } catch (err: any) {
      setMsg(err?.response?.data?.error || "Save failed");
    }
  }

  async function loadTransactions() {
    try {
      const r = await api.get("/tokens/transactions");
      setTransactions(r.data.transactions || []);
    } catch (e) {
      setTransactions([]);
    }
  }

  async function loadAdminLogs() {
    try {
      const r = await api.get("/admin/audit", { params: { limit: 200 } });
      setAdminLogs(r.data.logs || []);
    } catch (e) {
      setAdminLogs([]);
    }
  }

  async function loadAdminUsers() {
    try {
      const r = await api.get("/admin/users", { params: { limit: 500 } });
      setAdminUsers(r.data.users || []);
    } catch (e) {
      setAdminUsers([]);
    }
  }

  function getCoverUrl(albumId: number) {
    const base = (
      import.meta.env.VITE_API_URL || "http://localhost:3000"
    ).replace(/\/$/, "");
    const apiBase = base.includes("/api") ? base : `${base}/api`;
    return `${apiBase}/albums/${albumId}/cover`;
  }

  async function adminBanUser(userId: number, ban: boolean) {
    try {
      await api.post(`/admin/users/${userId}/ban`, { ban });
      await loadAdminUsers();
      await loadAdminLogs();
    } catch (e) {
      console.error(e);
      alert(
        "Operation failed: " + (e as any)?.response?.data?.error ||
          "Unknown error"
      );
    }
  }

  async function adminSetRole(userId: number, role: string) {
    try {
      await api.post(`/admin/users/${userId}/role`, { role });
      await loadAdminUsers();
      await loadAdminLogs();
      if (user && user.user_id === userId)
        window.dispatchEvent(new CustomEvent("auth-changed"));
    } catch (e) {
      console.error(e);
      alert(
        "Operation failed: " + (e as any)?.response?.data?.error ||
          "Unknown error"
      );
    }
  }

  if (loading) return <div style={{ padding: 20 }}>Loading...</div>;
  if (!user)
    return (
      <div style={{ padding: 20 }}>
        You must be logged in to view your profile.
      </div>
    );

  // Admins see a compact admin-only view
  if (isAdmin) {
    return (
      <div className="max-w-6xl mx-auto px-4 py-8">
        <div className="mb-8">
          <h1 className="text-3xl font-bold text-foreground">Admin Panel</h1>
          <p className="text-muted mt-2">{user.email}</p>
        </div>

        <div className="grid md:grid-cols-2 gap-8">
          {/* Audit Logs */}
          <div className="bg-card border border-border rounded-lg p-6">
            <h2 className="text-xl font-semibold text-foreground mb-4">
              Audit Logs
            </h2>
            <div className="max-h-96 overflow-y-auto space-y-3">
              {adminLogs.length === 0 ? (
                <div className="text-center py-8 text-muted">No logs yet</div>
              ) : (
                adminLogs.map((l: any) => (
                  <div
                    key={l.audit_id}
                    className="bg-secondary rounded-lg p-3 text-sm border border-border"
                  >
                    <div className="flex items-center justify-between mb-1">
                      <span className="font-medium text-foreground">
                        {l.action}
                      </span>
                      <span className="text-xs text-muted">
                        {l.target_type}#{l.target_id}
                      </span>
                    </div>
                    <div className="text-xs text-muted">
                      {new Date(l.created_at).toLocaleString()}
                      {l.user_id && ` • by ${l.user_id}`}
                    </div>
                    {l.description && (
                      <div className="mt-1 text-xs text-muted/70">
                        {String(l.description).slice(0, 200)}
                      </div>
                    )}
                  </div>
                ))
              )}
            </div>
          </div>

          {/* Users Management */}
          <div className="bg-card border border-border rounded-lg p-6">
            <h2 className="text-xl font-semibold text-foreground mb-4">
              Users
            </h2>
            <div className="max-h-96 overflow-y-auto space-y-2">
              {adminUsers.length === 0 ? (
                <div className="text-center py-8 text-muted">
                  No users found
                </div>
              ) : (
                adminUsers.map((au: any) => {
                  const isAdmin = au.roles?.some(
                    (r: string) => r && r.toLowerCase().includes("admin")
                  );
                  return (
                    <div
                      key={au.user_id}
                      className="bg-secondary rounded-lg p-3 flex items-center justify-between hover:border-primary/30 border border-border transition-colors"
                    >
                      <div className="flex-1 min-w-0">
                        <div className="font-medium text-foreground text-sm truncate">
                          {au.display_name || au.email}
                        </div>
                        <div className="text-xs text-muted mt-1 space-y-0.5">
                          <div>{au.email}</div>
                          <div className="flex gap-2">
                            <span>{au.roles?.join(", ") || "user"}</span>
                            <span>
                              {au.is_active ? "✓ Active" : "✕ Banned"}
                            </span>
                          </div>
                        </div>
                      </div>
                      <div className="flex gap-2 ml-4 flex-shrink-0">
                        <button
                          onClick={() =>
                            adminBanUser(au.user_id, !au.is_active)
                          }
                          disabled={isAdmin}
                          className="px-3 py-1.5 text-xs font-medium rounded-lg border border-border hover:bg-secondary disabled:opacity-50 disabled:cursor-not-allowed transition-colors"
                          title={
                            isAdmin
                              ? "Cannot ban other admins"
                              : au.is_active
                              ? "Ban user"
                              : "Unban user"
                          }
                        >
                          {au.is_active ? "Ban" : "Unban"}
                        </button>
                        <button
                          onClick={() => adminSetRole(au.user_id, "user")}
                          disabled={isAdmin}
                          className="px-3 py-1.5 text-xs font-medium rounded-lg border border-destructive text-destructive hover:bg-destructive/10 disabled:opacity-50 disabled:cursor-not-allowed transition-colors"
                          title={
                            isAdmin
                              ? "Cannot modify other admins"
                              : "Remove admin"
                          }
                        >
                          ✕ Admin
                        </button>
                      </div>
                    </div>
                  );
                })
              )}
            </div>
          </div>
        </div>
      </div>
    );
  }

  async function becomeArtist() {
    setMsg(null);
    try {
      const r = await api.post("/users/be-artist");
      setUser(r.data.user);
      setProfile(r.data.profile);
      setIsArtist(!!r.data.is_artist);
      setMsg("You are now an artist");
      window.dispatchEvent(new CustomEvent("auth-changed"));
    } catch (err: any) {
      setMsg(err?.response?.data?.error || "Operation failed");
    }
  }

  return (
    <div className="max-w-4xl mx-auto px-4 py-8">
      {/* Profile Header */}
      <div className="bg-card border border-border rounded-lg p-8 mb-8">
        <h1 className="text-3xl font-bold text-foreground mb-2">
          {user.display_name || "My Profile"}
        </h1>
        <p className="text-muted mb-6">{user.email}</p>

        <div className="grid md:grid-cols-3 gap-4 mb-6">
          <div className="bg-secondary rounded-lg p-4">
            <p className="text-sm text-muted mb-1">Token Balance</p>
            <p className="text-2xl font-bold text-accent">
              {balance?.substring(0, 7) || "—"}
            </p>
          </div>
          <div className="bg-secondary rounded-lg p-4">
            <p className="text-sm text-muted mb-1">Member Since</p>
            <p className="text-sm font-medium text-foreground">
              {new Date(user.created_at).toLocaleDateString()}
            </p>
          </div>
          <div className="bg-secondary rounded-lg p-4">
            <p className="text-sm text-muted mb-1">Status</p>
            <p
              className={`text-sm font-medium ${
                user.is_active ? "text-green-600" : "text-destructive"
              }`}
            >
              {user.is_active ? "✓ Active" : "✕ Banned"}
            </p>
          </div>
        </div>

        {!isArtist && (
          <button
            onClick={becomeArtist}
            className="px-4 py-2 rounded-lg bg-primary text-primary-foreground hover:opacity-90 transition-opacity font-medium"
          >
            Become an Artist
          </button>
        )}
      </div>

      <div className="grid md:grid-cols-2 gap-8">
        {/* Edit Profile */}
        <div className="bg-card border border-border rounded-lg p-8">
          <h2 className="text-2xl font-bold text-foreground mb-6">
            Edit Profile
          </h2>
          <form onSubmit={save} className="space-y-5">
            <div>
              <label className="block text-sm font-medium text-foreground mb-2">
                Display Name
              </label>
              <input
                value={form.display_name}
                onChange={(e) =>
                  setForm({ ...form, display_name: e.target.value })
                }
                className="w-full px-4 py-2 border border-border rounded-lg bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary/50 transition-smooth"
              />
            </div>
            <div>
              <label className="block text-sm font-medium text-foreground mb-2">
                Bio
              </label>
              <textarea
                value={form.bio}
                onChange={(e) => setForm({ ...form, bio: e.target.value })}
                rows={3}
                className="w-full px-4 py-2 border border-border rounded-lg bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary/50 transition-smooth resize-none"
              />
            </div>
            <div>
              <label className="block text-sm font-medium text-foreground mb-2">
                Country
              </label>
              <input
                value={form.country}
                onChange={(e) => setForm({ ...form, country: e.target.value })}
                className="w-full px-4 py-2 border border-border rounded-lg bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary/50 transition-smooth"
              />
            </div>
            <div>
              <label className="block text-sm font-medium text-foreground mb-2">
                Birthdate
              </label>
              <input
                value={form.birthdate || ""}
                onChange={(e) =>
                  setForm({ ...form, birthdate: e.target.value })
                }
                type="date"
                className="w-full px-4 py-2 border border-border rounded-lg bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary/50 transition-smooth"
              />
            </div>
            {msg && (
              <div
                className={`p-3 rounded-lg text-sm ${
                  msg === "Saved"
                    ? "bg-primary/10 text-primary"
                    : "bg-destructive/10 text-destructive"
                }`}
              >
                {msg}
              </div>
            )}
            <button
              type="submit"
              className="w-full px-4 py-2 rounded-lg bg-primary text-primary-foreground hover:opacity-90 transition-opacity font-medium"
            >
              Save Changes
            </button>
          </form>
        </div>

        {/* Transactions */}
        <div className="bg-card border border-border rounded-lg p-8">
          <div className="flex items-center justify-between mb-6">
            <h2 className="text-2xl font-bold text-foreground">Transactions</h2>
            <button
              onClick={() => loadTransactions()}
              className="text-sm px-3 py-1.5 rounded-lg border border-border hover:bg-secondary transition-colors"
            >
              Refresh
            </button>
          </div>
          <div className="space-y-2 max-h-96 overflow-y-auto">
            {transactions.length === 0 ? (
              <div className="text-center py-8 text-muted">
                No transactions yet
              </div>
            ) : (
              transactions.map((tx) => (
                <div
                  key={tx.tx_id}
                  className="bg-secondary rounded-lg p-3 text-sm"
                >
                  <div className="flex items-center justify-between mb-1">
                    <span className="font-medium text-foreground">
                      {tx.amount}
                    </span>
                    <span
                      className={`px-2 py-0.5 rounded text-xs font-medium ${
                        tx.status === "completed"
                          ? "bg-primary/20 text-primary"
                          : "bg-muted/20 text-muted"
                      }`}
                    >
                      {tx.type}
                    </span>
                  </div>
                  <p className="text-xs text-muted">{tx.description}</p>
                  <p className="text-xs text-muted/60 mt-1">
                    {new Date(tx.created_at).toLocaleString()}
                  </p>
                </div>
              ))
            )}
          </div>
        </div>
      </div>

      {/* Music Content */}
      {music && (
        <div className="mt-8">
          <h2 className="text-2xl font-bold text-foreground mb-6">My Music</h2>

          {isArtist && (
            <div className="space-y-8">
              {/* Tracks */}
              {Array.isArray(music?.tracks) && music.tracks.length > 0 && (
                <div className="bg-card border border-border rounded-lg p-6">
                  <h3 className="text-xl font-semibold text-foreground mb-4">
                    Your Tracks
                  </h3>
                  <div className="space-y-2 max-h-64 overflow-y-auto">
                    {music.tracks.map((t: any) => (
                      <div
                        key={t.track_id}
                        className="flex items-center justify-between bg-secondary rounded-lg p-3"
                      >
                        <div>
                          <p className="font-medium text-foreground">
                            {t.title}
                          </p>
                          <p className="text-xs text-muted">
                            {new Date(t.created_at).toLocaleDateString()}
                          </p>
                        </div>
                        <span className="text-xs text-muted">
                          {t.duration_seconds}s
                        </span>
                      </div>
                    ))}
                  </div>
                </div>
              )}

              {/* Albums */}
              {Array.isArray(music?.albums) && music.albums.length > 0 && (
                <div className="bg-card border border-border rounded-lg p-6">
                  <h3 className="text-xl font-semibold text-foreground mb-4">
                    Your Albums
                  </h3>
                  <div className="grid md:grid-cols-2 gap-4">
                    {music.albums.map((a: any) => (
                      <div
                        key={a.album_id}
                        className="bg-secondary rounded-lg p-4 flex items-center gap-4"
                      >
                        <div className="w-20 h-20 rounded-md overflow-hidden bg-gradient-to-br from-primary/5 to-secondary/5 flex-shrink-0">
                          {a.has_cover ? (
                            <img
                              src={getCoverUrl(a.album_id)}
                              alt={a.title}
                              className="w-full h-full object-cover"
                              onError={(e) => {
                                (e.target as HTMLImageElement).src =
                                  "data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='100' height='100'%3E%3Crect fill='%23e0e0e0' width='100' height='100'/%3E%3C/svg%3E";
                              }}
                            />
                          ) : (
                            <div className="w-full h-full flex items-center justify-center text-muted-foreground/40">
                              <svg
                                width="48"
                                height="48"
                                viewBox="0 0 24 24"
                                fill="none"
                                xmlns="http://www.w3.org/2000/svg"
                              >
                                <rect
                                  width="24"
                                  height="24"
                                  rx="3"
                                  fill="%23EAEAEA"
                                />
                                <path d="M9 8L15 12L9 16V8Z" fill="%23999" />
                              </svg>
                            </div>
                          )}
                        </div>
                        <div>
                          <p className="font-medium text-foreground">
                            {a.title}
                          </p>
                          <p className="text-sm text-muted mt-1">
                            {a.release_date}
                          </p>
                        </div>
                      </div>
                    ))}
                  </div>
                </div>
              )}
            </div>
          )}

          {/* Playlists */}
          {Array.isArray(music?.playlists) && music.playlists.length > 0 && (
            <div className="bg-card border border-border rounded-lg p-6 mt-6">
              <h3 className="text-xl font-semibold text-foreground mb-4">
                Your Playlists
              </h3>
              <div className="space-y-4">
                {music.playlists.map((p: any) => (
                  <div
                    key={p.playlist_id}
                    className="bg-secondary rounded-lg p-4"
                  >
                    <div className="flex items-start justify-between">
                      <div>
                        <p className="font-medium text-foreground">{p.name}</p>
                        {p.is_default && (
                          <p className="text-xs text-accent mt-1">
                            Default playlist
                          </p>
                        )}
                      </div>
                      <div className="text-sm text-muted">
                        {p.tracks?.length || 0} track
                        {(p.tracks?.length || 0) === 1 ? "" : "s"}
                      </div>
                    </div>

                    {/* Tracks list */}
                    {p.tracks && p.tracks.length > 0 ? (
                      <div className="mt-3 space-y-2">
                        {p.tracks.map((t: any) => (
                          <div
                            key={t.track_id}
                            className="flex items-center justify-between bg-card rounded p-2"
                          >
                            <div>
                              <div className="font-medium text-foreground">
                                {t.title}
                              </div>
                              {t.artist_name && (
                                <div className="text-xs text-muted">
                                  {t.artist_name}
                                </div>
                              )}
                            </div>
                            <div className="text-xs text-muted">
                              {t.duration_seconds}s
                            </div>
                          </div>
                        ))}
                      </div>
                    ) : (
                      <div className="mt-3 text-sm text-muted">
                        No tracks in this playlist
                      </div>
                    )}
                  </div>
                ))}
              </div>
            </div>
          )}

          {/* Followed Artists */}
          {followedArtists.length > 0 && (
            <div className="bg-card border border-border rounded-lg p-6 mt-8">
              <h3 className="text-xl font-semibold text-foreground mb-4">
                Followed Artists
              </h3>
              <div className="space-y-2">
                {followedArtists.map((fa) => (
                  <div
                    key={fa.artist_id}
                    className="flex items-center justify-between bg-secondary rounded-lg p-3"
                  >
                    <Link
                      to={`/artists/${fa.artist_id}`}
                      className="font-medium text-primary hover:text-primary/80"
                    >
                      {fa.name}
                    </Link>
                    <button
                      onClick={async () => {
                        try {
                          await api.delete(`/artists/${fa.artist_id}/follow`);
                          setFollowedArtists((s) =>
                            s.filter((x) => x.artist_id !== fa.artist_id)
                          );
                        } catch (e) {
                          console.error(e);
                        }
                      }}
                      className="text-xs px-2 py-1 rounded border border-destructive text-destructive hover:bg-destructive/10 transition-colors"
                    >
                      Unfollow
                    </button>
                  </div>
                ))}
              </div>
            </div>
          )}
        </div>
      )}
    </div>
  );
}
