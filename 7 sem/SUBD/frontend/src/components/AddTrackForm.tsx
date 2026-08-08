import React, { useState } from "react";
import api from "../api/api";

export default function AddTrackForm({ onDone }: any) {
  const [form, setForm] = useState({
    title: "",
    duration_seconds: "",
    genre: "",
    is_public: true,
  });
  const [file, setFile] = useState<File | null>(null);
  const [msg, setMsg] = useState<string | null>(null);
  const [loading, setLoading] = useState(false);

  async function submit(e: React.FormEvent) {
    e.preventDefault();
    if (!form.title) return setMsg("Title required");
    if (!file) return setMsg("Audio file required");
    setLoading(true);
    setMsg(null);
    try {
      const fd = new FormData();
      fd.append("title", form.title);
      fd.append("duration_seconds", String(form.duration_seconds || ""));
      if (form.genre) fd.append("genre", form.genre);
      fd.append("audio", file);
      fd.append("is_public", String(form.is_public));
      await api.post("/tracks", fd);
      setMsg("Uploaded");
      setForm({ title: "", duration_seconds: "", genre: "", is_public: true });
      setFile(null);
      if (onDone) onDone();
    } catch (err: any) {
      setMsg(err?.response?.data?.error || "Upload failed");
    } finally {
      setLoading(false);
      setTimeout(() => setMsg(null), 2000);
    }
  }

  return (
    <form onSubmit={submit} className="space-y-4">
      <div>
        <label className="block text-sm font-medium text-foreground mb-2">
          Title
        </label>
        <input
          value={form.title}
          onChange={(e) => setForm({ ...form, title: e.target.value })}
          className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary disabled:opacity-50"
        />
      </div>

      <div>
        <label className="block text-sm font-medium text-foreground mb-2">
          Duration (sec)
        </label>
        <input
          type="number"
          value={form.duration_seconds}
          onChange={(e) =>
            setForm({ ...form, duration_seconds: e.target.value })
          }
          className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary"
        />
      </div>

      <div>
        <label className="block text-sm font-medium text-foreground mb-2">
          Genre
        </label>
        <input
          value={form.genre}
          onChange={(e) => setForm({ ...form, genre: e.target.value })}
          className="w-full px-3 py-2 rounded-md border border-border bg-background text-foreground focus:outline-none focus:ring-2 focus:ring-primary"
        />
      </div>

      <div>
        <label className="block text-sm font-medium text-foreground mb-2">
          Audio
        </label>
        <input
          type="file"
          accept="audio/*"
          onChange={(e) => setFile(e.target.files ? e.target.files[0] : null)}
          className="w-full file:mr-4 file:py-2 file:px-4 file:rounded file:border-0 file:bg-primary file:text-primary-foreground"
        />
      </div>

      <div className="flex items-center gap-2">
        <input
          id="publicTrack"
          type="checkbox"
          checked={form.is_public}
          onChange={(e) => setForm({ ...form, is_public: e.target.checked })}
          className="w-4 h-4"
        />
        <label htmlFor="publicTrack" className="text-sm text-foreground">
          Public
        </label>
      </div>

      {msg && <div className="text-sm text-muted">{msg}</div>}

      <div>
        <button
          type="submit"
          disabled={loading}
          className="px-4 py-2 rounded-lg bg-primary text-primary-foreground hover:opacity-90 transition-opacity font-medium"
        >
          {loading ? "Uploading..." : "Add track"}
        </button>
      </div>
    </form>
  );
}
