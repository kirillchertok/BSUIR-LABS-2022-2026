import React, { useState } from "react";
import api from "../api/api";

export default function AlbumAddTracks({ album, onDone }: any) {
  const [tracks, setTracks] = useState<any[]>([]);
  const [msg, setMsg] = useState<string | null>(null);
  const [loading, setLoading] = useState(false);

  function onFiles(fls: FileList | null) {
    if (!fls) return;
    const newItems: any[] = [];
    for (let i = 0; i < fls.length; i++) {
      const f = fls[i];
      newItems.push({
        file: f,
        title: f.name.replace(/\.[^/.]+$/, ""),
        duration_seconds: "",
        genre: "",
        is_public: true,
      });
    }
    setTracks((prev) => {
      const existingNames = new Set(prev.map((t) => t.file?.name));
      const toAdd = newItems.filter((n) => !existingNames.has(n.file.name));
      return [...prev, ...toAdd];
    });
  }

  async function submit(e: React.FormEvent) {
    e.preventDefault();
    if (!tracks || tracks.length === 0) return setMsg("Select files");
    for (let i = 0; i < tracks.length; i++) {
      if (!tracks[i].duration_seconds && tracks[i].duration_seconds !== 0)
        return setMsg(`Duration required for ${tracks[i].title}`);
    }
    setLoading(true);
    setMsg(null);
    try {
      const fd = new FormData();
      const meta = tracks.map((t) => ({
        title: t.title,
        duration_seconds: t.duration_seconds,
        genre: t.genre || null,
        is_public: t.is_public === false ? false : true,
      }));
      fd.append("tracks_meta", JSON.stringify(meta));
      for (let i = 0; i < tracks.length; i++)
        fd.append("tracks", tracks[i].file);
      await api.post(`/albums/${album.album_id}/tracks`, fd);
      setMsg("Uploaded");
      setTracks([]);
      if (onDone) onDone();
    } catch (err: any) {
      setMsg(err?.response?.data?.error || "Upload failed");
    } finally {
      setLoading(false);
      setTimeout(() => setMsg(null), 2000);
    }
  }

  return (
    <form onSubmit={submit} style={{ marginTop: 8 }}>
      <div className="form-row">
        <label>Add tracks to album</label>
        <input
          type="file"
          accept="audio/*"
          multiple
          onChange={(e) => onFiles(e.target.files)}
        />
      </div>

      {tracks.length > 0 && (
        <div style={{ marginTop: 8 }}>
          <div className="muted">{tracks.length} track(s) prepared</div>
          {tracks.map((t, idx) => (
            <div
              key={idx}
              style={{
                borderBottom: "1px solid #eee",
                paddingBottom: 8,
                marginBottom: 8,
              }}
            >
              <div
                style={{
                  display: "flex",
                  justifyContent: "space-between",
                  alignItems: "center",
                }}
              >
                <div className="form-row" style={{ margin: 0 }}>
                  <label>File</label>
                  <div>{t.file.name}</div>
                </div>
                <div>
                  <button
                    type="button"
                    className="btn-sm"
                    onClick={() => {
                      const a = [...tracks];
                      a.splice(idx, 1);
                      setTracks(a);
                    }}
                  >
                    Remove
                  </button>
                </div>
              </div>
              <div className="form-row">
                <label>Title</label>
                <input
                  value={t.title}
                  onChange={(e) => {
                    const a = [...tracks];
                    a[idx] = { ...a[idx], title: e.target.value };
                    setTracks(a);
                  }}
                />
              </div>
              <div className="form-row">
                <label>Duration (seconds)</label>
                <input
                  type="number"
                  value={t.duration_seconds}
                  onChange={(e) => {
                    const a = [...tracks];
                    a[idx] = { ...a[idx], duration_seconds: e.target.value };
                    setTracks(a);
                  }}
                />
              </div>
              <div className="form-row">
                <label>Genre</label>
                <input
                  value={t.genre}
                  onChange={(e) => {
                    const a = [...tracks];
                    a[idx] = { ...a[idx], genre: e.target.value };
                    setTracks(a);
                  }}
                />
              </div>
              <div className="form-row">
                <label>
                  <input
                    type="checkbox"
                    checked={t.is_public}
                    onChange={(e) => {
                      const a = [...tracks];
                      a[idx] = { ...a[idx], is_public: e.target.checked };
                      setTracks(a);
                    }}
                  />{" "}
                  Public
                </label>
              </div>
            </div>
          ))}
        </div>
      )}

      {msg && <div className="muted">{msg}</div>}
      <div style={{ marginTop: 8 }}>
        <button type="submit" disabled={loading}>
          Upload
        </button>
      </div>
    </form>
  );
}
