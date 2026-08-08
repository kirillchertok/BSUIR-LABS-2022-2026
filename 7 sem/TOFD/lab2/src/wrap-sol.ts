import 'dotenv/config';
import {
  Connection,
  Keypair,
  LAMPORTS_PER_SOL,
  SystemProgram,
  Transaction,
} from "@solana/web3.js";
import {
  createAssociatedTokenAccountInstruction,
  createSyncNativeInstruction,
  getAssociatedTokenAddress,
  NATIVE_MINT,
} from "@solana/spl-token";
import { loadKeypair } from './utils/loadKeypair.ts';

const connection = new Connection("https://api.devnet.solana.com", "confirmed");

const owner = loadKeypair();

async function wrapSol() {
  const amount = 0.5 * LAMPORTS_PER_SOL;
  const ata = await getAssociatedTokenAddress(NATIVE_MINT, owner.publicKey);

  const tx = new Transaction().add(
    createAssociatedTokenAccountInstruction(
      owner.publicKey,
      ata,
      owner.publicKey,
      NATIVE_MINT,
    ),
    SystemProgram.transfer({
      fromPubkey: owner.publicKey,
      toPubkey: ata,
      lamports: amount,
    }),
    createSyncNativeInstruction(ata),
  );

  tx.feePayer = owner.publicKey;
  tx.recentBlockhash = (await connection.getLatestBlockhash()).blockhash;
  tx.sign(owner);

  const sig = await connection.sendRawTransaction(tx.serialize());
  console.log("Wrapped SOL tx:", sig);
  console.log("WSOL ATA:", ata.toBase58());
}

wrapSol().catch(console.error);
