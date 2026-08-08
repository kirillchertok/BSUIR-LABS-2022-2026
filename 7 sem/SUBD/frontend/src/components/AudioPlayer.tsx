import React, { useEffect, useRef, useState } from "react";
import { Play, Pause, Volume2, VolumeX } from "lucide-react";

type Props = {
  src: string;
  title?: string;
  artist?: string;
  onEnded?: (listenedSeconds?: number) => void;
  playing?: boolean;
};

function fmt(t: number) {
  if (!isFinite(t) || isNaN(t)) return "0:00";
  const s = Math.floor(t % 60)
    .toString()
    .padStart(2, "0");
  const m = Math.floor(t / 60);
  return `${m}:${s}`;
}

export default function AudioPlayer({
  src,
  title,
  artist,
  onEnded,
  playing: externallyPlaying,
}: Props) {
  const audioRef = useRef<HTMLAudioElement | null>(null);
  const [playing, setPlaying] = useState(false);
  const [current, setCurrent] = useState(0);
  const [duration, setDuration] = useState<number | null>(null);
  const [volume, setVolume] = useState(1);
  const [muted, setMuted] = useState(false);
  const [seeking, setSeeking] = useState(false);

  useEffect(() => {
    if (!audioRef.current) audioRef.current = new Audio();
    const a = audioRef.current;
    a.src = src;
    a.preload = "metadata";
    a.onloadedmetadata = () => setDuration(a.duration || 0);
    a.ontimeupdate = () => {
      if (!seeking) setCurrent(a.currentTime);
    };
    a.onended = () => {
      setPlaying(false);
      const listened = Math.round(a.currentTime || a.duration || 0);
      onEnded && onEnded(listened);
    };
    a.onpause = () => setPlaying(false);
    a.onplay = () => setPlaying(true);
    a.volume = volume;
    a.muted = muted;

    if (externallyPlaying) {
      a.play().catch(() => {
        // autoplay may be blocked, ignore
      });
    }

    return () => {
      a.pause();
    };
  }, [src, externallyPlaying]);

  useEffect(() => {
    const a = audioRef.current;
    if (!a) return;
    a.volume = volume;
  }, [volume]);

  useEffect(() => {
    const a = audioRef.current;
    if (!a) return;
    a.muted = muted;
  }, [muted]);

  function toggle() {
    const a = audioRef.current;
    if (!a) return;
    if (playing) a.pause();
    else a.play();
  }

  function seekTo(frac: number) {
    const a = audioRef.current;
    if (!a) return;
    const pos = Math.max(0, Math.min((duration || 0) * frac, duration || 0));
    a.currentTime = pos;
    setCurrent(pos);
  }

  return (
    <div
      className="bg-card border border-border rounded-lg p-4 shadow-lg"
      role="region"
      aria-label={`Audio player ${title || ""}`}
    >
      <div className="flex flex-col gap-4">
        {/* Track Info */}
        <div>
          <h3 className="font-semibold text-foreground text-lg">
            {title || "Unknown"}
          </h3>
          <p className="text-sm text-muted">{artist || "Unknown artist"}</p>
        </div>

        {/* Progress Bar */}
        <div className="space-y-2">
          <input
            className="w-full h-1 bg-secondary rounded-full cursor-pointer accent-primary"
            type="range"
            min={0}
            max={1000}
            value={duration ? (current / duration) * 1000 : 0}
            onMouseDown={() => setSeeking(true)}
            onMouseUp={() => setSeeking(false)}
            onChange={(e) => {
              const val = Number(e.target.value);
              const frac = val / 1000;
              seekTo(frac);
            }}
          />
          <div className="flex justify-between text-xs text-muted">
            <span>{fmt(current)}</span>
            <span>{duration ? fmt(duration) : "0:00"}</span>
          </div>
        </div>

        {/* Controls */}
        <div className="flex items-center justify-between gap-4">
          <button
            onClick={toggle}
            className="inline-flex items-center justify-center gap-2 px-4 py-2 bg-primary text-primary-foreground rounded-lg font-medium hover:opacity-90 transition-opacity"
          >
            {playing ? (
              <>
                <Pause className="w-4 h-4" />
                <span className="hidden sm:inline">Pause</span>
              </>
            ) : (
              <>
                <Play className="w-4 h-4" />
                <span className="hidden sm:inline">Play</span>
              </>
            )}
          </button>

          {/* Volume Control */}
          <div className="flex items-center gap-2 ml-auto">
            <button
              onClick={() => setMuted(!muted)}
              className="p-2 text-muted hover:text-foreground transition-colors"
              aria-label={muted ? "Unmute" : "Mute"}
            >
              {muted ? (
                <VolumeX className="w-4 h-4" />
              ) : (
                <Volume2 className="w-4 h-4" />
              )}
            </button>
            <input
              type="range"
              min={0}
              max={100}
              value={Math.round(volume * 100)}
              onChange={(e) => setVolume(Number(e.target.value) / 100)}
              className="w-24 h-1 bg-secondary rounded-full cursor-pointer accent-primary"
              aria-label="Volume"
            />
          </div>
        </div>
      </div>
    </div>
  );
}
