import React, { useEffect, useState } from "react";
import { useParams } from "react-router-dom";
import api from "../api/api";
import { usePlayer } from "../context/PlayerContext";
import { Heart, Play, Loader2, Disc3, Music } from "lucide-react";

export default function ArtistPage() {
  const { id } = useParams();
  const [artist, setArtist] = useState<any | null>(null);
  const [albums, setAlbums] = useState<any[]>([]);
  const [tracks, setTracks] = useState<any[]>([]);
  const [isFollowed, setIsFollowed] = useState(false);
  const [loading, setLoading] = useState(true);
  const player = usePlayer();

  function getCoverUrl(albumId: number) {
    const base = (
      import.meta.env.VITE_API_URL || "http://localhost:3000"
    ).replace(/\/$/, "");
    const apiBase = base.includes("/api") ? base : `${base}/api`;
    return `${apiBase}/albums/${albumId}/cover`;
  }

  useEffect(() => {
    async function load() {
      if (!id) return;
      setLoading(true);
      try {
        const r = await api.get(`/artists/${id}`);
        setArtist(r.data.artist);
        setAlbums(r.data.albums || []);
        setTracks(r.data.tracks || []);
        setIsFollowed(!!r.data.is_followed);
      } catch (e) {
        console.error(e);
        setArtist(null);
      } finally {
        setLoading(false);
      }
    }
    load();
  }, [id]);

  async function loadAlbumTracks(albumId: number) {
    setAlbums((prev) =>
      prev.map((a) =>
        a.album_id === albumId ? { ...a, _tracksLoading: true } : a
      )
    );
    try {
      const r = await api.get(`/albums/${albumId}`);
      const tracks = r.data.tracks || [];
      setAlbums((prev) =>
        prev.map((a) =>
          a.album_id === albumId ? { ...a, tracks, _tracksLoading: false } : a
        )
      );
    } catch (e) {
      setAlbums((prev) =>
        prev.map((a) =>
          a.album_id === albumId
            ? { ...a, tracks: [], _tracksLoading: false }
            : a
        )
      );
    }
  }

  if (loading) {
    return (
      <div className="flex items-center justify-center min-h-[calc(100vh-64px)]">
        <Loader2 className="w-6 h-6 animate-spin text-muted" />
      </div>
    );
  }

  if (!artist) {
    return (
      <div className="flex items-center justify-center min-h-[calc(100vh-64px)]">
        <div className="text-center">
          <Disc3 className="w-12 h-12 text-muted/40 mx-auto mb-4" />
          <h2 className="text-2xl font-bold text-foreground mb-2">
            Artist Not Found
          </h2>
          <p className="text-muted">
            The artist you're looking for doesn't exist.
          </p>
        </div>
      </div>
    );
  }

  return (
    <div className="max-w-6xl mx-auto px-4 py-8">
      {/* Artist Header */}
      <div className="bg-gradient-to-br from-primary/10 to-secondary rounded-lg p-8 mb-8 border border-border">
        <div className="flex items-start justify-between gap-6">
          <div className="flex-1">
            <h1 className="text-4xl font-bold text-foreground mb-2">
              {artist.name}
            </h1>
            {artist.bio && (
              <p className="text-lg text-muted max-w-2xl">{artist.bio}</p>
            )}
          </div>
          <button
            onClick={async () => {
              try {
                if (isFollowed) {
                  await api.delete(`/artists/${artist.artist_id}/follow`);
                  setIsFollowed(false);
                } else {
                  await api.post(`/artists/${artist.artist_id}/follow`);
                  setIsFollowed(true);
                }
              } catch (e) {
                console.error(e);
              }
            }}
            className={`inline-flex items-center gap-2 px-6 py-3 rounded-lg font-medium transition-opacity whitespace-nowrap ${
              isFollowed
                ? "bg-destructive text-destructive-foreground hover:opacity-90"
                : "bg-primary text-primary-foreground hover:opacity-90"
            }`}
          >
            <Heart className={`w-5 h-5 ${isFollowed ? "fill-current" : ""}`} />
            {isFollowed ? "Following" : "Follow"}
          </button>
        </div>
      </div>

      {/* Tracks Section */}
      {tracks.length > 0 && (
        <div className="mb-12">
          <h2 className="text-2xl font-bold text-foreground mb-6">
            Popular Tracks
          </h2>
          <div className="space-y-2">
            {tracks.map((t: any) => (
              <div
                key={t.track_id}
                className="bg-card border border-border rounded-lg p-4 hover:border-primary/30 transition-smooth flex items-center justify-between group"
              >
                <div className="flex-1 min-w-0">
                  <h3 className="font-semibold text-foreground">{t.title}</h3>
                  {t.genre && <p className="text-sm text-muted">{t.genre}</p>}
                </div>
                <button
                  onClick={() =>
                    player.play({
                      track_id: t.track_id,
                      title: t.title,
                      artist_name: artist.name,
                    })
                  }
                  className="ml-4 flex-shrink-0 inline-flex items-center justify-center p-2 rounded-lg bg-primary text-primary-foreground hover:opacity-90 transition-opacity"
                >
                  <Play className="w-4 h-4 fill-current" />
                </button>
              </div>
            ))}
          </div>
        </div>
      )}

      {/* Albums Section */}
      {albums.length > 0 && (
        <div>
          <h2 className="text-2xl font-bold text-foreground mb-6">Albums</h2>
          <div className="grid md:grid-cols-2 lg:grid-cols-3 gap-4">
            {albums.map((a: any) => (
              <div
                key={a.album_id}
                className="bg-card border border-border rounded-lg overflow-hidden hover:border-primary/30 transition-smooth"
              >
                <div className="bg-secondary aspect-square flex items-center justify-center">
                  <img
                    src={getCoverUrl(a.album_id)}
                    alt={a.title}
                    className="w-full h-full object-cover"
                    onError={(e) => {
                      (e.target as HTMLImageElement).src =
                        "data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='100' height='100'%3E%3Crect fill='%23e0e0e0' width='100' height='100'/%3E%3C/svg%3E";
                    }}
                  />
                </div>
                <div className="p-4">
                  <h3 className="font-semibold text-foreground truncate">
                    {a.title}
                  </h3>
                  <p className="text-sm text-muted mt-1">{a.release_date}</p>
                  {a.description && (
                    <p className="text-sm text-muted/70 mt-2 line-clamp-2">
                      {a.description}
                    </p>
                  )}

                  {/* Show tracks toggle */}
                  {!a._tracksLoading && !a.tracks && (
                    <button
                      onClick={() => loadAlbumTracks(a.album_id)}
                      className="mt-3 inline-flex items-center gap-2 px-3 py-2 bg-secondary text-secondary-foreground rounded hover:bg-secondary/90 transition-colors text-sm font-medium"
                    >
                      <Music className="w-4 h-4" />
                      Show Tracks
                    </button>
                  )}

                  {a._tracksLoading && (
                    <div className="flex items-center gap-2 mt-3">
                      <Loader2 className="w-4 h-4 animate-spin text-primary" />
                      <span className="text-sm text-muted">Loading...</span>
                    </div>
                  )}

                  {a.tracks && (
                    <div className="mt-3 space-y-2">
                      {a.tracks.length === 0 ? (
                        <div className="text-muted text-sm">
                          No tracks in album
                        </div>
                      ) : (
                        a.tracks.map((t: any) => (
                          <div
                            key={t.track_id}
                            className="flex items-center justify-between bg-secondary rounded p-2"
                          >
                            <div>
                              <div className="font-medium text-foreground">
                                {t.title}
                              </div>
                              {t.genre && (
                                <div className="text-xs text-muted">
                                  {t.genre}
                                </div>
                              )}
                            </div>
                            <div className="text-xs text-muted">
                              {t.duration_seconds}s
                            </div>
                          </div>
                        ))
                      )}
                    </div>
                  )}
                </div>
              </div>
            ))}
          </div>
        </div>
      )}

      {tracks.length === 0 && albums.length === 0 && (
        <div className="text-center py-12">
          <Disc3 className="w-12 h-12 text-muted/40 mx-auto mb-4" />
          <p className="text-muted">No tracks or albums available yet</p>
        </div>
      )}
    </div>
  );
}
