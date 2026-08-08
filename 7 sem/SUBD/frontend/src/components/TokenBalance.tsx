import React, { useEffect, useState } from "react";
import api from "../api/api";
import { Coins } from "lucide-react";

export default function TokenBalance() {
  const [balance, setBalance] = useState<string | null>(null);

  useEffect(() => {
    let mounted = true;
    api
      .get("/tokens/balance")
      .then((r) => {
        if (mounted) setBalance(r.data.balance);
      })
      .catch(() => {
        if (mounted) setBalance(null);
      });
    return () => {
      mounted = false;
    };
  }, []);

  return (
    <div className="inline-flex items-center gap-2 px-4 py-2 rounded-lg bg-accent/10 border border-accent/20">
      <Coins className="w-4 h-4 text-accent" />
      <span className="text-sm font-semibold text-accent">
        {balance !== null ? balance : "—"}
      </span>
    </div>
  );
}
