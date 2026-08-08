import React, { useEffect, useState } from "react";
import api from "../api/api";
import TrackItem from "../components/TrackItem";
import AddTrackForm from "../components/AddTrackForm";
import AlbumAddTracks from "../components/AlbumAddTracks";
import {
  Search,
  Music,
  Disc3,
  ListMusic,
  Plus,
  Loader2,
  AlertCircle,
} from "lucide-react";

export default function TracksPage() {
  const [tab, setTab] = useState<"tracks" | "albums" | "playlists">("tracks");
  const [q, setQ] = useState("");
  const [tracks, setTracks] = useState<any[]>([]);
  const [albums, setAlbums] = useState<any[]>([]);
  const [playlists, setPlaylists] = useState<any[]>([]);
  const [loading, setLoading] = useState(false);
  const [defaultPlaylistId, setDefaultPlaylistId] = useState<number | null>(
    null
  );
  const [isArtist, setIsArtist] = useState(false);
  const [artistId, setArtistId] = useState<number | null>(null);

  function getCoverUrl(id: number) {
    const base = (
      import.meta.env.VITE_API_URL || "http://localhost:3000"
    ).replace(/\/$/, "");
    const apiBase = base.includes("/api") ? base : `${base}/api`;
    return `${apiBase}/albums/${id}/cover`;
  }

  useEffect(() => {
    // Ensure a valid tab is always selected
    if (!["tracks", "albums", "playlists"].includes(tab)) setTab("tracks");
    loadUser();
    loadData();
  }, [tab, q]);

  async function loadUser() {
    try {
      const r = await api.get("/users/me");
      const music = r.data.music || {};
      if (music.playlists && Array.isArray(music.playlists)) {
        const def = music.playlists.find((p: any) => p.is_default);
        if (def) setDefaultPlaylistId(def.playlist_id);
      }
      setIsArtist(!!r.data.is_artist);
      if (r.data.artist) setArtistId(r.data.artist.artist_id || null);
    } catch (err) {
      setDefaultPlaylistId(null);
      setIsArtist(false);
      setArtistId(null);
    }
  }

  async function loadData() {
    setLoading(true);
    try {
      if (tab === "tracks") {
        const r = await api.get("/tracks", { params: { q } });
        setTracks(r.data);
      } else if (tab === "albums") {
        const r = await api.get("/albums", { params: { q } });
        setAlbums(r.data);
      } else if (tab === "playlists") {
        const r = await api.get("/playlists");
        const pls = r.data;
        const detailed = await Promise.all(
          pls.map(async (p: any) => {
            try {
              const d = await api.get(`/playlists/${p.playlist_id}`);
              return { ...p, tracks: d.data.tracks };
            } catch (e) {
              return { ...p, tracks: [] };
            }
          })
        );
        setPlaylists(detailed);
      }
    } catch (err) {
      // ignore
    } finally {
      setLoading(false);
    }
  }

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

  function CreatePlaylistForm({ onDone }: any) {
    const [name, setName] = useState("");
    const [msg, setMsg] = useState<string | null>(null);
    const [isError, setIsError] = useState(false);
    const [loadingC, setLoadingC] = useState(false);

    async function submit(e: React.FormEvent) {
      e.preventDefault();
      if (!name.trim()) {
        setMsg("Playlist name is required");
        setIsError(true);
        return;
      }
      setLoadingC(true);
      setIsError(false);
      try {
        await api.post("/playlists", { name });
        setName("");
        setMsg("Playlist created!");
        setIsError(false);
        if (onDone) onDone();
      } catch (err: any) {
        setMsg(err?.response?.data?.error || "Failed to create playlist");
        setIsError(true);
      } finally {
        setLoadingC(false);
        setTimeout(() => setMsg(null), 3000);
      }
    }

    return (
      <form onSubmit={submit} className="flex flex-col gap-3">
        <div className="flex gap-2">
          <input
            type="text"
            placeholder="Playlist name"
            value={name}
            onChange={(e) => setName(e.target.value)}
            disabled={loadingC}
            className="flex-1 px-3 py-2 rounded-md border border-border bg-background text-foreground placeholder:text-muted-foreground focus:outline-none focus:ring-2 focus:ring-primary disabled:opacity-50"
          />
          <button
            type="submit"
            disabled={loadingC}
            className="px-4 py-2 bg-primary text-primary-foreground rounded-md hover:bg-primary/90 disabled:opacity-50 transition-colors flex items-center gap-2"
          >
            {loadingC ? (
              <Loader2 className="w-4 h-4 animate-spin" />
            ) : (
              <Plus className="w-4 h-4" />
            )}
            Create
          </button>
        </div>
        {msg && (
          <div
            className={`flex items-center gap-2 px-3 py-2 rounded-md text-sm ${
              isError
                ? "bg-destructive/10 text-destructive"
                : "bg-green-500/10 text-green-700"
            }`}
          >
            {isError && <AlertCircle className="w-4 h-4" />}
            {msg}
          </div>
        )}
      </form>
    );
  }

  function onTrackAdded(track: any) {
    if (tab === "playlists") loadData();
  }

  // Album creation UI for artists
  const [albumForm, setAlbumForm] = useState({
    title: "",
    description: "",
    release_date: "",
  });
  const [albumTracks, setAlbumTracks] = useState<any[]>([]);
  console.log(albumTracks);
  const [albumCover, setAlbumCover] = useState<File | null>(null);
  const [creatingMsg, setCreatingMsg] = useState<string | null>(null);
  const [creatingError, setCreatingError] = useState(false);
  const [creatingLoading, setCreatingLoading] = useState(false);

  async function createAlbum(e: React.FormEvent) {
    e.preventDefault();
    if (!albumForm.title.trim()) {
      setCreatingMsg("Album title is required");
      setCreatingError(true);
      return;
    }

    for (let i = 0; i < albumTracks.length; i++) {
      const t = albumTracks[i];
      if (!t.file) {
        setCreatingMsg("All tracks must include a file");
        setCreatingError(true);
        return;
      }
      if (!t.duration_seconds && t.duration_seconds !== 0) {
        setCreatingMsg(
          `Specify duration for track "${t.title || t.file.name}"`
        );
        setCreatingError(true);
        return;
      }
    }

    const fd = new FormData();
    fd.append("title", albumForm.title);
    if (albumForm.description) fd.append("description", albumForm.description);
    if (albumForm.release_date)
      fd.append("release_date", albumForm.release_date);

    if (albumTracks.length > 0) {
      const meta = albumTracks.map((t) => ({
        title: t.title,
        duration_seconds: t.duration_seconds,
        genre: t.genre || null,
        is_public: t.is_public === false ? false : true,
      }));
      fd.append("tracks_meta", JSON.stringify(meta));
      for (let i = 0; i < albumTracks.length; i++)
        fd.append("tracks", albumTracks[i].file);
    }

    if (albumCover) {
      fd.append("cover", albumCover);
    }

    setCreatingLoading(true);
    setCreatingError(false);
    try {
      await api.post("/albums", fd);
      setCreatingMsg("Album created!");
      setCreatingError(false);
      setAlbumForm({ title: "", description: "", release_date: "" });
      setAlbumTracks([]);
      setAlbumCover(null);
      setTab("albums");
      loadData();
    } catch (err: any) {
      setCreatingMsg(err?.response?.data?.error || "Failed to create album");
      setCreatingError(true);
    } finally {
      setCreatingLoading(false);
      setTimeout(() => setCreatingMsg(null), 4000);
    }
  }

  const tabs = [
    { id: "tracks", label: "Tracks", icon: Music },
    { id: "albums", label: "Albums", icon: Disc3 },
    { id: "playlists", label: "Playlists", icon: ListMusic },
  ] as const;

  return (
    <div className="min-h-screen bg-background">
      <div className="max-w-7xl mx-auto px-4 py-8">
        {/* Header */}
        <div className="mb-8">
          <h1 className="text-3xl font-bold text-foreground mb-2">Music</h1>
          <p className="text-muted-foreground">
            Manage your tracks, albums and playlists
          </p>
        </div>

        {/* Tabs */}
        <div className="flex gap-2 mb-6 border-b border-border">
          {tabs.map(({ id, label, icon: Icon }) => (
            <button
              key={id}
              onClick={() => setTab(id as any)}
              className={`flex items-center gap-2 px-4 py-3 font-medium text-sm transition-colors border-b-2 -mb-px ${
                tab === id
                  ? "border-primary text-primary"
                  : "border-transparent hover:text-foreground"
              }`}
            >
              <Icon className="w-4 h-4" />
              {label}
            </button>
          ))}
        </div>

        {/* Search */}
        <div className="mb-6">
          <div className="relative max-w-sm">
            <Search className="absolute left-3 top-1/2 transform -translate-y-1/2 w-4 h-4 text-muted-foreground" />
            <input
              type="text"
              placeholder={`Search ${
                tab === "tracks"
                  ? "tracks"
                  : tab === "albums"
                  ? "albums"
                  : "playlists"
              }...`}
              value={q}
              onChange={(e) => setQ(e.target.value)}
              className="w-full pl-10 pr-4 py-2 rounded-md border border-border bg-background text-foreground placeholder:text-muted-foreground focus:outline-none focus:ring-2 focus:ring-primary"
            />
          </div>
        </div>

        {/* Content */}
        <div className="space-y-6">
          {/* TRACKS TAB */}
          {tab === "tracks" && (
            <div className="space-y-6">
              {/* Add Track Form for Artists */}
              {isArtist && (
                <div className="border border-border rounded-lg p-6 bg-card">
                  <div className="flex items-center gap-2 mb-4">
                    <Plus className="w-5 h-5 text-primary" />
                    <h3 className="text-lg font-semibold text-foreground">
                      Add Track
                    </h3>
                  </div>
                  <AddTrackForm onDone={() => loadData()} />
                </div>
              )}

              {/* Loading State */}
              {loading && (
                <div className="flex items-center justify-center py-12">
                  <Loader2 className="w-8 h-8 animate-spin text-primary" />
                  <span className="ml-2 text-muted-foreground">
                    Loading tracks...
                  </span>
                </div>
              )}

              {/* Empty State */}
              {!loading && tracks.length === 0 && (
                <div className="flex flex-col items-center justify-center py-12 rounded-lg border border-border border-dashed">
                  <Music className="w-12 h-12 text-muted-foreground/30 mb-3" />
                  <p className="text-muted-foreground">No tracks found</p>
                </div>
              )}

              {/* Tracks List */}
              {!loading && tracks.length > 0 && (
                <div className="space-y-3">
                  {tracks.map((t) => (
                    <div
                      key={t.track_id}
                      className="border border-border rounded-lg p-4 bg-card hover:bg-card/80 transition-colors"
                    >
                      <TrackItem
                        track={t}
                        defaultPlaylistId={defaultPlaylistId}
                        onAdded={onTrackAdded}
                      />
                    </div>
                  ))}
                </div>
              )}
            </div>
          )}

          {/* ALBUMS TAB */}
          {tab === "albums" && (
            <div className="space-y-6">
              {/* Create Album Form for Artists */}
              {isArtist && (
                <div className="border border-border rounded-lg p-6 bg-card">
                  <div className="flex items-center gap-2 mb-6">
                    <Plus className="w-5 h-5 text-primary" />
                    <h3 className="text-lg font-semibold text-foreground">
                      Create Album
                    </h3>
                  </div>

                  <form onSubmit={createAlbum} className="space-y-4">
                    {/* Title */}
                    <div>
                      <label className="block text-sm font-medium text-foreground mb-2">
                        Title <span className="text-destructive">*</span>
                      </label>
                      <input
                        type="text"
                        value={albumForm.title}
                        onChange={(e) =>
                          setAlbumForm({ ...albumForm, title: e.target.value })
                        }
                        disabled={creatingLoading}
                        className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary disabled:opacity-50"
                        placeholder="Album title"
                      />
                    </div>

                    {/* Description */}
                    <div>
                      <label className="block text-sm font-medium text-foreground mb-2">
                        Description
                      </label>
                      <textarea
                        value={albumForm.description}
                        onChange={(e) =>
                          setAlbumForm({
                            ...albumForm,
                            description: e.target.value,
                          })
                        }
                        disabled={creatingLoading}
                        className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary disabled:opacity-50"
                        placeholder="Album description"
                        rows={3}
                      />
                    </div>

                    {/* Release Date */}
                    <div>
                      <label className="block text-sm font-medium text-foreground mb-2">
                        Release Date
                      </label>
                      <input
                        type="date"
                        value={albumForm.release_date}
                        onChange={(e) =>
                          setAlbumForm({
                            ...albumForm,
                            release_date: e.target.value,
                          })
                        }
                        disabled={creatingLoading}
                        className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary disabled:opacity-50"
                      />
                    </div>

                    {/* Cover Image */}
                    <div>
                      <label className="block text-sm font-medium text-foreground mb-2">
                        Album cover
                      </label>
                      <div className="relative">
                        <input
                          type="file"
                          accept="image/*"
                          onChange={(e) =>
                            setAlbumCover(
                              e.target.files ? e.target.files[0] : null
                            )
                          }
                          disabled={creatingLoading}
                          className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary disabled:opacity-50 file:mr-4 file:py-2 file:px-4 file:rounded file:border-0 file:bg-primary file:text-primary-foreground"
                        />
                        {albumCover && (
                          <p className="text-xs text-muted-foreground mt-1">
                            ✓ {albumCover.name}
                          </p>
                        )}
                      </div>
                    </div>

                    {/* Tracks Upload */}
                    <div>
                      <label className="block text-sm font-medium text-foreground mb-2">
                        Track audio files
                      </label>
                      <input
                        type="file"
                        accept="audio/*"
                        multiple
                        onChange={(e) => {
                          const files = e.target.files;
                          if (!files) return;
                          const newItems: any[] = [];
                          for (let i = 0; i < files.length; i++) {
                            const f = files[i];
                            newItems.push({
                              file: f,
                              title: f.name.replace(/\.[^/.]+$/, ""),
                              duration_seconds: "",
                              genre: "",
                              is_public: true,
                            });
                          }
                          setAlbumTracks((prev) => {
                            const existingNames = new Set(
                              prev.map((t) => t.file?.name)
                            );
                            const toAdd = newItems.filter(
                              (n) => !existingNames.has(n.file.name)
                            );
                            return [...prev, ...toAdd];
                          });
                        }}
                        disabled={creatingLoading}
                        className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary disabled:opacity-50 file:mr-4 file:py-2 file:px-4 file:rounded file:border-0 file:bg-primary file:text-primary-foreground"
                      />
                    </div>

                    {/* Tracks Metadata */}
                    {albumTracks.length > 0 && (
                      <div className="mt-6 p-4 bg-muted rounded-lg border border-border">
                        <div className="flex items-center gap-2 mb-4">
                          <Music className="w-4 h-4 text-primary" />
                          <p className="text-sm font-medium text-foreground">
                            {albumTracks.length} track
                            {albumTracks.length === 1 ? "" : "s"} ready to
                            upload
                          </p>
                        </div>

                        <div className="space-y-4">
                          {albumTracks.map((t, idx) => (
                            <div
                              key={idx}
                              className="p-4 bg-card rounded-lg border border-border space-y-3"
                            >
                              <div className="flex items-center justify-between">
                                <div className="flex-1">
                                  <p className="text-sm font-medium text-foreground">
                                    File:
                                  </p>
                                  <p className="text-xs text-muted-foreground">
                                    {t.file.name}
                                  </p>
                                </div>
                                <button
                                  type="button"
                                  onClick={() => {
                                    const a = [...albumTracks];
                                    a.splice(idx, 1);
                                    setAlbumTracks(a);
                                  }}
                                  className="px-3 py-1 text-xs bg-destructive/10 text-destructive rounded hover:bg-destructive/20 transition-colors"
                                >
                                  Remove
                                </button>
                              </div>

                              <div className="grid grid-cols-1 gap-3">
                                <div>
                                  <label className="block text-xs font-medium text-foreground mb-1">
                                    Track title
                                  </label>
                                  <input
                                    type="text"
                                    value={t.title}
                                    onChange={(e) => {
                                      const a = [...albumTracks];
                                      a[idx] = {
                                        ...a[idx],
                                        title: e.target.value,
                                      };
                                      setAlbumTracks(a);
                                    }}
                                    className="w-full px-2 py-1 rounded text-sm border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary"
                                  />
                                </div>

                                <div className="grid grid-cols-2 gap-3">
                                  <div>
                                    <label className="block text-xs font-medium text-foreground mb-1">
                                      Duration (sec){" "}
                                      <span className="text-destructive">
                                        *
                                      </span>
                                    </label>
                                    <input
                                      type="number"
                                      value={t.duration_seconds}
                                      onChange={(e) => {
                                        const a = [...albumTracks];
                                        a[idx] = {
                                          ...a[idx],
                                          duration_seconds: e.target.value,
                                        };
                                        setAlbumTracks(a);
                                      }}
                                      className="w-full px-2 py-1 rounded text-sm border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary"
                                    />
                                  </div>
                                  <div>
                                    <label className="block text-xs font-medium text-foreground mb-1">
                                      Genre
                                    </label>
                                    <input
                                      type="text"
                                      value={t.genre}
                                      onChange={(e) => {
                                        const a = [...albumTracks];
                                        a[idx] = {
                                          ...a[idx],
                                          genre: e.target.value,
                                        };
                                        setAlbumTracks(a);
                                      }}
                                      className="w-full px-2 py-1 rounded text-sm border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary"
                                    />
                                  </div>
                                </div>

                                <label className="flex items-center gap-2 cursor-pointer">
                                  <input
                                    type="checkbox"
                                    checked={t.is_public}
                                    onChange={(e) => {
                                      const a = [...albumTracks];
                                      a[idx] = {
                                        ...a[idx],
                                        is_public: e.target.checked,
                                      };
                                      setAlbumTracks(a);
                                    }}
                                    className="w-4 h-4 rounded border-border"
                                  />
                                  <span className="text-sm text-foreground">
                                    Public track
                                  </span>
                                </label>
                              </div>
                            </div>
                          ))}
                        </div>
                      </div>
                    )}

                    {/* Message */}
                    {creatingMsg && (
                      <div
                        className={`flex items-center gap-2 px-4 py-3 rounded-md text-sm ${
                          creatingError
                            ? "bg-destructive/10 text-destructive"
                            : "bg-green-500/10 text-green-700"
                        }`}
                      >
                        {creatingError && <AlertCircle className="w-4 h-4" />}
                        {creatingMsg}
                      </div>
                    )}

                    <button
                      type="submit"
                      disabled={creatingLoading}
                      className="w-full px-4 py-2 bg-primary text-primary-foreground rounded-md hover:bg-primary/90 disabled:opacity-50 transition-colors flex items-center justify-center gap-2 font-medium"
                    >
                      {creatingLoading ? (
                        <>
                          <Loader2 className="w-4 h-4 animate-spin" />
                          Creating...
                        </>
                      ) : (
                        <>
                          <Plus className="w-4 h-4" />
                          Create Album
                        </>
                      )}
                    </button>
                  </form>
                </div>
              )}

              {/* Loading State */}
              {loading && (
                <div className="flex items-center justify-center py-12">
                  <Loader2 className="w-8 h-8 animate-spin text-primary" />
                  <span className="ml-2 text-muted-foreground">
                    Loading albums...
                  </span>
                </div>
              )}

              {/* Empty State */}
              {!loading && albums.length === 0 && (
                <div className="flex flex-col items-center justify-center py-12 rounded-lg border border-border border-dashed">
                  <Disc3 className="w-12 h-12 text-muted-foreground/30 mb-3" />
                  <p className="text-muted-foreground">No albums found</p>
                </div>
              )}

              {/* Albums Grid */}
              {!loading && albums.length > 0 && (
                <div className="grid grid-cols-1 md:grid-cols-2 gap-6">
                  {albums.map((a) => (
                    <div
                      key={a.album_id}
                      className="border border-border rounded-lg p-6 bg-card overflow-hidden hover:shadow-md transition-shadow"
                    >
                      {/* Album Header */}
                      <div className="flex gap-4 mb-6">
                        {a.has_cover ? (
                          <img
                            src={getCoverUrl(a.album_id)}
                            alt={a.title}
                            className="w-32 h-32 object-cover rounded-lg flex-shrink-0"
                          />
                        ) : (
                          <div className="w-32 h-32 rounded-lg flex items-center justify-center flex-shrink-0 bg-gradient-to-br from-primary/5 to-secondary/5 text-muted-foreground">
                            <Disc3 className="w-12 h-12 text-muted-foreground/40" />
                          </div>
                        )}
                        <div className="flex-1 flex flex-col justify-between">
                          <div>
                            <h4 className="font-semibold text-foreground text-lg mb-1">
                              {a.title}
                            </h4>
                            {a.description && (
                              <p className="text-xs text-muted-foreground line-clamp-2 mb-2">
                                {a.description}
                              </p>
                            )}
                            {a.release_date && (
                              <p className="text-xs text-muted-foreground">
                                Release: {a.release_date}
                              </p>
                            )}
                          </div>
                        </div>
                      </div>

                      {/* Album Add Tracks */}
                      {isArtist && artistId === a.artist_id && (
                        <div className="mb-4 p-3 bg-muted rounded border border-border">
                          <AlbumAddTracks album={a} onDone={() => loadData()} />
                        </div>
                      )}

                      {/* Show Tracks Button */}
                      {!a._tracksLoading && !a.tracks && (
                        <button
                          onClick={() => loadAlbumTracks(a.album_id)}
                          className="w-full px-3 py-2 bg-secondary text-secondary-foreground rounded hover:bg-secondary/90 transition-colors text-sm font-medium flex items-center justify-center gap-2"
                        >
                          <Music className="w-4 h-4" />
                          Show Tracks
                        </button>
                      )}

                      {/* Loading Tracks */}
                      {a._tracksLoading && (
                        <div className="flex items-center justify-center py-4">
                          <Loader2 className="w-4 h-4 animate-spin text-primary" />
                          <span className="ml-2 text-sm text-muted-foreground">
                            Loading...
                          </span>
                        </div>
                      )}

                      {/* Tracks List */}
                      {a.tracks && (
                        <div className="space-y-2">
                          <p className="text-xs font-medium text-muted-foreground uppercase">
                            {a.tracks.length} track
                            {a.tracks.length === 1 ? "" : "s"}
                          </p>
                          {a.tracks.length === 0 ? (
                            <p className="text-sm text-muted-foreground italic">
                              No tracks in album
                            </p>
                          ) : (
                            <div className="space-y-2">
                              {a.tracks.map((t: any) => (
                                <div
                                  key={t.track_id}
                                  className="p-2 bg-muted rounded text-sm"
                                >
                                  <div className="flex items-start justify-between gap-2">
                                    <div className="flex-1 min-w-0">
                                      <TrackItem
                                        track={t}
                                        defaultPlaylistId={defaultPlaylistId}
                                      />
                                    </div>
                                  </div>
                                  {defaultPlaylistId && (
                                    <button
                                      onClick={async () => {
                                        try {
                                          await api.post(
                                            `/playlists/${defaultPlaylistId}/tracks`,
                                            { track_id: t.track_id }
                                          );
                                          loadData();
                                        } catch (e) {
                                          // ignore
                                        }
                                      }}
                                      className="mt-2 w-full px-2 py-1 bg-primary/10 text-primary text-xs rounded hover:bg-primary/20 transition-colors"
                                    >
                                      Add to favorites
                                    </button>
                                  )}
                                </div>
                              ))}
                            </div>
                          )}
                        </div>
                      )}
                    </div>
                  ))}
                </div>
              )}
            </div>
          )}

          {/* PLAYLISTS TAB */}
          {tab === "playlists" && (
            <div className="space-y-6">
              {/* Create Playlist Form */}
              <div className="border border-border rounded-lg p-6 bg-card">
                <div className="flex items-center gap-2 mb-4">
                  <Plus className="w-5 h-5 text-primary" />
                  <h3 className="text-lg font-semibold text-foreground">
                    Create Playlist
                  </h3>
                </div>
                <CreatePlaylistForm onDone={() => loadData()} />
              </div>

              {/* Loading State */}
              {loading && (
                <div className="flex items-center justify-center py-12">
                  <Loader2 className="w-8 h-8 animate-spin text-primary" />
                  <span className="ml-2 text-muted-foreground">
                    Loading playlists...
                  </span>
                </div>
              )}

              {/* Empty State */}
              {!loading && playlists.length === 0 && (
                <div className="flex flex-col items-center justify-center py-12 rounded-lg border border-border border-dashed">
                  <ListMusic className="w-12 h-12 text-muted-foreground/30 mb-3" />
                  <p className="text-muted-foreground">No playlists found</p>
                </div>
              )}

              {/* Playlists Grid */}
              {!loading && playlists.length > 0 && (
                <div className="grid grid-cols-1 md:grid-cols-2 gap-6">
                  {playlists.map((p) => (
                    <div
                      key={p.playlist_id}
                      className="border border-border rounded-lg p-6 bg-card"
                    >
                      <div className="flex items-start gap-3 mb-4">
                        <ListMusic className="w-6 h-6 text-primary mt-1 flex-shrink-0" />
                        <div>
                          <h4 className="font-semibold text-foreground text-lg">
                            {p.name}
                          </h4>
                          {p.is_default && (
                            <span className="inline-block mt-1 px-2 py-1 text-xs bg-primary/10 text-primary rounded">
                              Default
                            </span>
                          )}
                        </div>
                      </div>

                      {/* Tracks */}
                      {Array.isArray(p.tracks) && p.tracks.length === 0 ? (
                        <div className="py-6 flex flex-col items-center justify-center">
                          <Music className="w-8 h-8 text-muted-foreground/30 mb-2" />
                          <p className="text-sm text-muted-foreground">
                            No tracks in playlist
                          </p>
                        </div>
                      ) : (
                        <div className="space-y-2">
                          <p className="text-xs font-medium text-muted-foreground uppercase mb-3">
                            {p.tracks?.length || 0} track
                            {(p.tracks?.length || 0) === 1 ? "" : "s"}
                          </p>
                          {Array.isArray(p.tracks) &&
                            p.tracks.map((t: any) => (
                              <div
                                key={t.track_id}
                                className="p-3 bg-muted rounded hover:bg-muted/80 transition-colors"
                              >
                                <TrackItem
                                  track={t}
                                  defaultPlaylistId={defaultPlaylistId}
                                  hideAddButton
                                />
                              </div>
                            ))}
                        </div>
                      )}
                    </div>
                  ))}
                </div>
              )}
            </div>
          )}
        </div>
      </div>
    </div>
  );
}
