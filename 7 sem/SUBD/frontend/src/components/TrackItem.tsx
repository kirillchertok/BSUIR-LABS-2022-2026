import React, { useState } from "react";
import api from "../api/api";
import { usePlayer } from "../context/PlayerContext";
import { Play, Plus, X, Check, Loader2 } from "lucide-react";

export default function TrackItem({
  track,
  defaultPlaylistId,
  onAdded,
  hideAddButton,
}: any) {
  const [loading, setLoading] = useState(false);
  const [msg, setMsg] = useState<string | null>(null);
  const [menuOpen, setMenuOpen] = useState(false);
  const [playlists, setPlaylists] = useState<any[] | null>(null);
  const [plLoading, setPlLoading] = useState(false);
  const player = usePlayer();

  function play() {
    player.play({
      track_id: track.track_id,
      title: track.title,
      artist_name: track.artist_name,
    });
  }

  async function openMenu() {
    setMsg(null);
    setMenuOpen((s) => !s);
    if (playlists !== null) return;
    setPlLoading(true);
    try {
      const r = await api.get("/playlists");
      setPlaylists(r.data);
    } catch (err) {
      setPlaylists([]);
    } finally {
      setPlLoading(false);
    }
  }

  React.useEffect(() => {
    function onDoc(e: MouseEvent) {
      const target = e.target as HTMLElement;
      if (!target.closest(".track-item-wrapper")) setMenuOpen(false);
    }
    if (menuOpen) document.addEventListener("click", onDoc);
    return () => document.removeEventListener("click", onDoc);
  }, [menuOpen]);

  async function addToPlaylist(pid: number) {
    setLoading(true);
    setMsg(null);
    try {
      await api.post(`/playlists/${pid}/tracks`, { track_id: track.track_id });
      setMsg("Added to playlist");
      setMenuOpen(false);
      if (onAdded) onAdded(track);
    } catch (err: any) {
      setMsg(err?.response?.data?.error || "Failed");
    } finally {
      setLoading(false);
      setTimeout(() => setMsg(null), 2000);
    }
  }

  return (
    <div className="track-item-wrapper group relative">
      <div className="bg-card border border-border rounded-lg p-4 hover:border-primary/30 transition-smooth">
        <div className="flex items-start justify-between">
          <div className="flex-1 min-w-0">
            <h3 className="font-semibold text-foreground truncate">
              {track.title}
            </h3>
            <p className="text-sm text-muted truncate">{track.artist_name}</p>
            {track.genre && (
              <p className="text-xs text-muted/60 mt-1">{track.genre}</p>
            )}
          </div>
          <div className="flex items-center gap-2 ml-4">
            <button
              onClick={play}
              className="inline-flex items-center justify-center p-2 rounded-lg bg-primary text-primary-foreground hover:opacity-90 transition-opacity"
              title="Play track"
            >
              <Play className="w-4 h-4 fill-current" />
            </button>
            {!hideAddButton && (
              <div className="relative">
                <button
                  onClick={openMenu}
                  disabled={plLoading}
                  className="inline-flex items-center justify-center p-2 rounded-lg border border-border hover:bg-secondary transition-colors disabled:opacity-50"
                  title="Add to playlist"
                >
                  <Plus className="w-4 h-4" />
                </button>

                {menuOpen && (
                  <div className="absolute right-0 top-full mt-2 bg-card border border-border rounded-lg shadow-lg z-50 min-w-[200px]">
                    <div className="p-2 border-b border-border flex items-center justify-between">
                      <span className="text-sm font-medium text-foreground">
                        Add to
                      </span>
                      <button
                        className="p-1 hover:bg-secondary rounded transition-colors"
                        onClick={() => setMenuOpen(false)}
                      >
                        <X className="w-4 h-4" />
                      </button>
                    </div>
                    {plLoading ? (
                      <div className="flex items-center justify-center p-4">
                        <Loader2 className="w-4 h-4 animate-spin text-muted" />
                      </div>
                    ) : playlists && playlists.length === 0 ? (
                      <div className="p-4 text-sm text-muted text-center">
                        No playlists yet
                      </div>
                    ) : (
                      <div className="max-h-64 overflow-y-auto">
                        {playlists?.map((p) => (
                          <button
                            key={p.playlist_id}
                            onClick={() => addToPlaylist(p.playlist_id)}
                            className="w-full text-left px-4 py-2 text-sm text-foreground hover:bg-secondary transition-colors flex items-center justify-between"
                            disabled={loading}
                          >
                            <span>{p.name}</span>
                            {loading ? (
                              <Loader2 className="w-4 h-4 animate-spin" />
                            ) : null}
                          </button>
                        ))}
                      </div>
                    )}
                  </div>
                )}
              </div>
            )}
          </div>
        </div>

        {msg && (
          <div className="flex items-center gap-2 mt-3 p-2 rounded bg-primary/10 text-sm text-primary">
            <Check className="w-4 h-4" />
            <span>{msg}</span>
          </div>
        )}
      </div>
    </div>
  );
}
