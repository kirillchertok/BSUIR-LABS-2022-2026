import { Keypair } from "@solana/web3.js";

export function loadKeypair(): Keypair {
  const array = Uint8Array.from([112,155,141,122,80,213,72,39,197,160,115,148,56,115,167,206,146,42,50,164,88,214,22,144,56,243,215,121,152,38,5,35,2,159,94,119,7,221,178,138,19,35,33,70,22,101,195,58,46,148,164,249,42,115,85,101,78,157,122,243,154,92,8,196]);
  return Keypair.fromSecretKey(array);
}