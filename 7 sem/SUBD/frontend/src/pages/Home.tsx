import React, { useEffect, useState, useRef } from "react";
import { Link } from "react-router-dom";
import api from "../api/api";
import TokenBalance from "../components/TokenBalance";
import { usePlayer } from "../context/PlayerContext";

type Track = {
  track_id: number;
  title: string;
  duration_seconds: number;
  artist_id: number | null;
  artist_name?: string | null;
};

export default function Home() {
  const [tracks, setTracks] = useState<Track[]>([]);
  const player = usePlayer();

  const [isArtist, setIsArtist] = useState(false);
  const [artists, setArtists] = useState<
    Array<{ artist_id: number; name: string }>
  >([]);
  const [followedArtistIds, setFollowedArtistIds] = useState<number[]>([]);
  const [artistQuery, setArtistQuery] = useState("");
  const [showAdd, setShowAdd] = useState(false);
  const [newTrack, setNewTrack] = useState({
    title: "",
    duration_seconds: 0,
    genre: "",
    file: null as File | null,
  });
  const [uploadProgress, setUploadProgress] = useState<number | null>(null);

  useEffect(() => {
    const load = () => {
      api
        .get("/tracks")
        .then((r) => setTracks(r.data))
        .catch(console.error);
      api
        .get("/users/me")
        .then((r) => setIsArtist(!!r.data.is_artist))
        .catch(() => setIsArtist(false));
    };
    load();
    const onAuth = () => load();
    window.addEventListener("auth-changed", onAuth as EventListener);
    return () =>
      window.removeEventListener("auth-changed", onAuth as EventListener);
  }, []);

  useEffect(() => {
    if (!artistQuery) {
      api
        .get("/artists")
        .then((r) => setArtists(r.data))
        .catch(() => setArtists([]));
      // also load followed artists if logged in
      api
        .get("/artists/following/list")
        .then((r) => setFollowedArtistIds(r.data.map((a: any) => a.artist_id)))
        .catch(() => setFollowedArtistIds([]));
      return;
    }
    const t = setTimeout(() => {
      api
        .get("/artists", { params: { q: artistQuery } })
        .then((r) => setArtists(r.data))
        .catch(() => setArtists([]));
    }, 250);
    return () => clearTimeout(t);
  }, [artistQuery]);

  function play(track: Track) {
    // use global player
    if (player.current && player.current.track_id === track.track_id) {
      player.stop();
    } else {
      player.play({
        track_id: track.track_id,
        title: track.title,
        artist_name: track.artist_name || undefined,
      });
    }
  }

  async function addTrack(e: React.FormEvent) {
    e.preventDefault();
    try {
      const fd = new FormData();
      fd.append("title", newTrack.title);
      fd.append("duration_seconds", String(newTrack.duration_seconds));
      fd.append("genre", newTrack.genre || "");
      if (newTrack.file)
        fd.append("audio", newTrack.file, (newTrack.file as File).name);
      setUploadProgress(0);
      await api.post("/tracks", fd, {
        headers: { "Content-Type": "multipart/form-data" },
        onUploadProgress: (ev: ProgressEvent) => {
          if (ev.lengthComputable)
            setUploadProgress(Math.round((ev.loaded / ev.total) * 100));
        },
      });
      setNewTrack({ title: "", duration_seconds: 0, genre: "", file: null });
      setShowAdd(false);
      setUploadProgress(null);
      const r = await api.get("/tracks");
      setTracks(r.data);
    } catch (err) {
      console.error(err);
      alert("Failed to add track");
      setUploadProgress(null);
    }
  }

  return (
    <div style={{ padding: 20 }}>
      <div
        style={{
          display: "flex",
          justifyContent: "space-between",
          alignItems: "center",
        }}
      >
        <h2>Tracks</h2>
        <TokenBalance />
      </div>

      {isArtist ? (
        <div style={{ marginTop: 12, marginBottom: 12 }}>
          <button onClick={() => setShowAdd((s) => !s)}>
            {showAdd ? "Cancel" : "Add track"}
          </button>
          {showAdd && (
            <form onSubmit={addTrack} style={{ marginTop: 8 }}>
              <div className="form-row">
                <label>Title</label>
                <input
                  value={newTrack.title}
                  onChange={(e) =>
                    setNewTrack({ ...newTrack, title: e.target.value })
                  }
                />
              </div>
              <div className="form-row">
                <label>Duration (seconds)</label>
                <input
                  type="number"
                  value={newTrack.duration_seconds}
                  onChange={(e) =>
                    setNewTrack({
                      ...newTrack,
                      duration_seconds: Number(e.target.value),
                    })
                  }
                />
              </div>
              <div className="form-row">
                <label>Genre</label>
                <input
                  value={newTrack.genre}
                  onChange={(e) =>
                    setNewTrack({ ...newTrack, genre: e.target.value })
                  }
                />
              </div>
              <div className="form-row">
                <label>Audio file</label>
                <input
                  type="file"
                  accept="audio/*"
                  onChange={(e) =>
                    setNewTrack({
                      ...newTrack,
                      file: e.target.files ? e.target.files[0] : null,
                    })
                  }
                />
                {uploadProgress !== null && (
                  <div className="hint">Uploading: {uploadProgress}%</div>
                )}
              </div>
              <div style={{ marginTop: 8 }}>
                <button type="submit">Create</button>
              </div>
            </form>
          )}
        </div>
      ) : (
        <div style={{ marginTop: 12, marginBottom: 12 }}>
          <h3>Artists</h3>
          <input
            placeholder="Search artists..."
            value={artistQuery}
            onChange={(e) => setArtistQuery(e.target.value)}
          />
          <div style={{ marginTop: 8 }}>
            {artists.map((a) => (
              <div
                key={a.artist_id}
                className="artist-row"
                style={{
                  display: "flex",
                  justifyContent: "space-between",
                  alignItems: "center",
                }}
              >
                <div>
                  <Link to={`/artists/${a.artist_id}`}>
                    <strong>{a.name}</strong>
                  </Link>
                  <div className="meta">{a.artist_id}</div>
                </div>
                <div>
                  {followedArtistIds.includes(a.artist_id) ? (
                    <button
                      className="btn-sm"
                      onClick={async () => {
                        try {
                          await api.delete(`/artists/${a.artist_id}/follow`);
                          setFollowedArtistIds((s) =>
                            s.filter((id) => id !== a.artist_id)
                          );
                        } catch (e) {
                          console.error(e);
                        }
                      }}
                    >
                      Unfollow
                    </button>
                  ) : (
                    <button
                      className="btn-sm"
                      onClick={async () => {
                        try {
                          await api.post(`/artists/${a.artist_id}/follow`);
                          setFollowedArtistIds((s) => [...s, a.artist_id]);
                        } catch (e) {
                          console.error(e);
                        }
                      }}
                    >
                      Follow
                    </button>
                  )}
                </div>
              </div>
            ))}
            {artists.length === 0 && <div>No artists</div>}
          </div>
        </div>
      )}

      <div className="tracks-list">
        {tracks.map((t) => (
          <div key={t.track_id} className="track-row">
            <div>
              <strong>{t.title}</strong>
              <div className="meta">
                {t.duration_seconds}s{" "}
                {t.artist_name ? ` • ${t.artist_name}` : ""}
              </div>
            </div>
            <div>
              <button onClick={() => play(t)}>
                {player.current && player.current.track_id === t.track_id
                  ? "Pause"
                  : "Play"}
              </button>
            </div>
          </div>
        ))}
        {tracks.length === 0 && <p>No tracks yet.</p>}
      </div>
    </div>
  );
}
