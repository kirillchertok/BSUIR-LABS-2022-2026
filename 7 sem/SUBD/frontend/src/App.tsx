import React from "react";
import { BrowserRouter, Routes, Route, Link } from "react-router-dom";
import Home from "./pages/Home";
import Welcome from "./pages/Welcome";
import ProfilePage from "./pages/Profile";
import ArtistsPage from "./pages/Artists";
import ArtistPage from "./pages/Artist";
import LoginPage from "./pages/Login";
import "./styles.css";
import { setAuthToken } from "./api/api";
import { useEffect, useState } from "react";
import api from "./api/api";
import { PlayerProvider, usePlayer } from "./context/PlayerContext";
import AudioPlayer from "./components/AudioPlayer";
import { LogOut, Music } from "lucide-react";

const TrackPageLoader = React.lazy(() => import("./pages/Tracks"));

function GlobalPlayer() {
  const { current, stop } = usePlayer() as any;
  if (!current) return null;
  const base = (
    import.meta.env.VITE_API_URL || "http://localhost:3000"
  ).replace(/\/$/, "");
  const apiBase = base.includes("/api")
    ? base
    : `${base.replace(/\/$/, "")}/api`;
  const src = `${apiBase}/tracks/${current.track_id}/audio`;
  return (
    <div className="fixed left-5 right-5 bottom-5 z-50">
      <div className="flex justify-end mb-2">
        <button
          onClick={() => stop()}
          className="px-3 py-2 text-sm font-medium text-foreground bg-card border border-border rounded-lg hover:bg-secondary transition-smooth"
        >
          Close
        </button>
      </div>
      <AudioPlayer
        src={src}
        title={current.title}
        artist={current.artist_name}
        playing={true}
        onEnded={async (listenedSeconds: number) => {
          try {
            await api.post("/listens", {
              track_id: current.track_id,
              duration_listened: listenedSeconds,
              completed: true,
            });
          } catch (e) {
            // ignore
          }
        }}
      />
    </div>
  );
}

export default function App() {
  const [userName, setUserName] = useState<string | null>(null);
  useEffect(() => {
    const load = () => {
      api
        .get("/users/me")
        .then((r) => setUserName(r.data.user.display_name || r.data.user.email))
        .catch(() => setUserName(null));
    };
    load();
    const onAuth = () => load();
    window.addEventListener("auth-changed", onAuth as EventListener);
    return () => {
      window.removeEventListener("auth-changed", onAuth as EventListener);
    };
  }, []);

  return (
    <PlayerProvider>
      <BrowserRouter>
        <div className="app min-h-screen flex flex-col bg-background">
          <header className="bg-card border-b border-border shadow-sm sticky top-0 z-40">
            <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8">
              <div className="flex justify-between items-center h-16">
                <Link to="/" className="flex items-center gap-2 group">
                  <Music className="w-6 h-6 text-primary group-hover:text-primary/80 transition-colors" />
                  <h1 className="text-xl font-bold text-foreground">
                    Streaming Service
                  </h1>
                </Link>
                <nav className="flex items-center gap-6">
                  <Link
                    to="/tracks"
                    className="text-sm font-medium hover:text-primary transition-colors"
                  >
                    Tracks
                  </Link>
                  <Link
                    to="/artists"
                    className="text-sm font-medium hover:text-primary transition-colors"
                  >
                    Artists
                  </Link>
                  <Link
                    to="/"
                    className="text-sm font-medium hover:text-primary transition-colors"
                  >
                    Home
                  </Link>
                  {userName ? (
                    <>
                      <Link
                        to="/profile"
                        className="text-sm font-medium text-muted hover:text-primary transition-colors"
                      >
                        {userName}
                      </Link>
                      <button
                        onClick={() => {
                          setAuthToken(null);
                          setUserName(null);
                          window.location.href = "/login";
                        }}
                        className="inline-flex items-center gap-2 px-3 py-2 text-sm font-medium rounded-lg bg-destructive text-destructive-foreground hover:opacity-90 transition-opacity"
                      >
                        <LogOut className="w-4 h-4" />
                        Logout
                      </button>
                    </>
                  ) : (
                    <Link
                      to="/login"
                      className="px-4 py-2 text-sm font-medium rounded-lg bg-primary text-primary-foreground hover:opacity-90 transition-opacity"
                    >
                      Login
                    </Link>
                  )}
                </nav>
              </div>
            </div>
          </header>
          <main className="flex-1">
            <Routes>
              <Route path="/" element={<Welcome />} />
              <Route path="/home" element={<Home />} />
              <Route
                path="/tracks"
                element={
                  <React.Suspense
                    fallback={
                      <div className="flex items-center justify-center py-12">
                        <div className="text-center">
                          <div className="text-muted">Loading tracks...</div>
                        </div>
                      </div>
                    }
                  >
                    <TrackPageLoader />
                  </React.Suspense>
                }
              />
              <Route path="/artists" element={<ArtistsPage />} />
              <Route path="/login" element={<LoginPage />} />
              <Route path="/profile" element={<ProfilePage />} />
              <Route path="/artists/:id" element={<ArtistPage />} />
            </Routes>
          </main>
          <GlobalPlayer />
        </div>
      </BrowserRouter>
    </PlayerProvider>
  );
}
