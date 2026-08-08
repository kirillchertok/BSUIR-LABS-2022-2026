import React, { createContext, useContext, useState } from "react";

type TrackRef = {
  track_id: number;
  title?: string;
  artist_name?: string;
} | null;

type PlayerContextType = {
  current: TrackRef;
  play: (t: TrackRef) => void;
  stop: () => void;
};

const PlayerContext = createContext<PlayerContextType | undefined>(undefined);

export function PlayerProvider({ children }: any) {
  const [current, setCurrent] = useState<TrackRef>(null);
  function play(t: TrackRef) {
    setCurrent(t);
  }
  function stop() {
    setCurrent(null);
  }
  return (
    <PlayerContext.Provider value={{ current, play, stop }}>
      {children}
    </PlayerContext.Provider>
  );
}

export function usePlayer() {
  const ctx = useContext(PlayerContext);
  if (!ctx) throw new Error("usePlayer must be used within PlayerProvider");
  return ctx;
}
