import React, { useEffect, useState } from "react";
import api from "../api/api";
import { Link } from "react-router-dom";
import { Search, Heart, Loader2 } from "lucide-react";

export default function ArtistsPage() {
  const [q, setQ] = useState("");
  const [artists, setArtists] = useState<any[]>([]);
  const [followedIds, setFollowedIds] = useState<number[]>([]);
  const [loading, setLoading] = useState(false);

  useEffect(() => {
    let cancelled = false;
    const t = setTimeout(async () => {
      setLoading(true);
      try {
        const artistsRes = await api.get("/artists", { params: { q } });
        let followedRes: any = { data: [] };
        try {
          followedRes = await api.get("/artists/following/list");
        } catch (e) {
          followedRes = { data: [] };
        }
        if (cancelled) return;
        setArtists(artistsRes.data || []);
        setFollowedIds((followedRes.data || []).map((x: any) => x.artist_id));
      } catch (e) {
        if (!cancelled) {
          setArtists([]);
          setFollowedIds([]);
        }
      } finally {
        if (!cancelled) setLoading(false);
      }
    }, 200);
    return () => {
      cancelled = true;
      clearTimeout(t);
    };
  }, [q]);

  async function follow(id: number) {
    try {
      await api.post(`/artists/${id}/follow`);
      setFollowedIds((s) => (s.includes(id) ? s : [...s, id]));
    } catch (e) {
      console.error(e);
      alert("Please login to follow artists");
    }
  }

  async function unfollow(id: number) {
    try {
      await api.delete(`/artists/${id}/follow`);
      setFollowedIds((s) => s.filter((x) => x !== id));
    } catch (e) {
      console.error(e);
      alert("Could not unfollow");
    }
  }

  return (
    <div className="max-w-6xl mx-auto px-4 py-8">
      <div className="mb-8">
        <h1 className="text-3xl font-bold text-foreground mb-4">
          Discover Artists
        </h1>
        <div className="relative max-w-md">
          <Search className="absolute left-3 top-1/2 -translate-y-1/2 w-4 h-4 text-muted" />
          <input
            placeholder="Search artists..."
            value={q}
            onChange={(e) => setQ(e.target.value)}
            className="w-full pl-10 pr-4 py-2 border border-border rounded-lg bg-background text-foreground placeholder-muted focus:outline-none focus:ring-2 focus:ring-primary/50 transition-smooth"
          />
        </div>
      </div>

      {loading ? (
        <div className="flex items-center justify-center py-12">
          <Loader2 className="w-6 h-6 animate-spin text-muted" />
        </div>
      ) : artists.length === 0 ? (
        <div className="text-center py-12">
          <p className="text-muted">No artists found</p>
        </div>
      ) : (
        <div className="grid md:grid-cols-2 lg:grid-cols-3 gap-4">
          {artists.map((a) => (
            <div
              key={a.artist_id}
              className="bg-card border border-border rounded-lg p-6 hover:border-primary/30 transition-smooth"
            >
              <Link to={`/artists/${a.artist_id}`}>
                <h3 className="text-lg font-semibold text-primary hover:text-primary/80 transition-colors">
                  {a.name}
                </h3>
              </Link>
              {a.bio && (
                <p className="text-sm text-muted mt-2 line-clamp-2">{a.bio}</p>
              )}
              <div className="mt-4 flex items-center gap-2">
                {followedIds.includes(a.artist_id) ? (
                  <button
                    onClick={() => unfollow(a.artist_id)}
                    className="flex-1 inline-flex items-center justify-center gap-2 px-4 py-2 rounded-lg bg-destructive text-destructive-foreground hover:opacity-90 transition-opacity font-medium text-sm"
                  >
                    <Heart className="w-4 h-4 fill-current" />
                    Following
                  </button>
                ) : (
                  <button
                    onClick={() => follow(a.artist_id)}
                    className="flex-1 inline-flex items-center justify-center gap-2 px-4 py-2 rounded-lg border border-border hover:bg-secondary transition-colors font-medium text-sm"
                  >
                    <Heart className="w-4 h-4" />
                    Follow
                  </button>
                )}
              </div>
            </div>
          ))}
        </div>
      )}
    </div>
  );
}
