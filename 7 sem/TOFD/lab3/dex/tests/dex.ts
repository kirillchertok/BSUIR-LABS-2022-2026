import * as anchor from "@coral-xyz/anchor";
import { Program } from "@coral-xyz/anchor";
import { Dex } from "../target/types/dex";
import {
  getAssociatedTokenAddressSync,
  TOKEN_PROGRAM_ID,
  createMint,
  createAssociatedTokenAccount,
  mintTo,
  getAccount,
} from "@solana/spl-token";

describe("DEX test with liquidity", () => {
  const provider = anchor.AnchorProvider.local();
  anchor.setProvider(provider);

  const program = anchor.workspace.Dex as Program<Dex>;
  const wallet = provider.wallet as anchor.Wallet;

  let mintA: anchor.web3.PublicKey;
  let mintB: anchor.web3.PublicKey;
  let poolPda: anchor.web3.PublicKey;
  let poolBump: number;

  let userAtaA: anchor.web3.PublicKey;
  let userAtaB: anchor.web3.PublicKey;
  let poolAtaA: anchor.web3.PublicKey;
  let poolAtaB: anchor.web3.PublicKey;

  const PRICE_NUMERATOR = new anchor.BN(1);
  const PRICE_DENOMINATOR = new anchor.BN(2);

  async function getBalances() {
    const userA = await getAccount(provider.connection, userAtaA);
    const userB = await getAccount(provider.connection, userAtaB);
    const poolA = await getAccount(provider.connection, poolAtaA);
    const poolB = await getAccount(provider.connection, poolAtaB);

    return {
      userA: Number(userA.amount),
      userB: Number(userB.amount),
      poolA: Number(poolA.amount),
      poolB: Number(poolB.amount),
    };
  }

  it("Initializes pool and adds liquidity", async () => {
    mintA = await createMint(
      provider.connection,
      wallet.payer,
      wallet.publicKey,
      null,
      9
    );
    mintB = await createMint(
      provider.connection,
      wallet.payer,
      wallet.publicKey,
      null,
      9
    );

    [poolPda, poolBump] = anchor.web3.PublicKey.findProgramAddressSync(
      [Buffer.from("pool"), mintA.toBuffer(), mintB.toBuffer()],
      program.programId
    );

    poolAtaA = getAssociatedTokenAddressSync(mintA, poolPda, true);
    poolAtaB = getAssociatedTokenAddressSync(mintB, poolPda, true);

    userAtaA = await createAssociatedTokenAccount(
      provider.connection,
      wallet.payer,
      mintA,
      wallet.publicKey
    );
    userAtaB = await createAssociatedTokenAccount(
      provider.connection,
      wallet.payer,
      mintB,
      wallet.publicKey
    );

    await mintTo(
      provider.connection,
      wallet.payer,
      mintA,
      userAtaA,
      wallet.publicKey,
      1_000_000_000
    );
    await mintTo(
      provider.connection,
      wallet.payer,
      mintB,
      userAtaB,
      wallet.publicKey,
      1_000_000_000
    );

    await program.methods
      .initialize(PRICE_NUMERATOR, PRICE_DENOMINATOR)
      .accounts({
        pool: poolPda,
        initializer: wallet.publicKey,
        mintA,
        mintB,
        poolAtaA,
        poolAtaB,
        tokenProgram: TOKEN_PROGRAM_ID,
        associatedTokenProgram: anchor.utils.token.ASSOCIATED_PROGRAM_ID,
        systemProgram: anchor.web3.SystemProgram.programId,
        rent: anchor.web3.SYSVAR_RENT_PUBKEY,
      })
      .rpc();

    console.log("✅ Pool initialized:", poolPda.toBase58());

    await mintTo(
      provider.connection,
      wallet.payer,
      mintA,
      poolAtaA,
      wallet.publicKey,
      500_000_000
    );
    await mintTo(
      provider.connection,
      wallet.payer,
      mintB,
      poolAtaB,
      wallet.publicKey,
      500_000_000
    );

    const poolAccount = await program.account.pool.fetch(poolPda);
    poolBump = poolAccount.bump;

    const before = await getBalances();
    console.log("💧 Liquidity added, balances:", before);
    console.log("Pool bump:", poolBump);
  });

  it("Performs buy (send B → receive A)", async () => {
    const before = await getBalances();

    await program.methods
      .buy(new anchor.BN(100_000_000)) // 0.1 B
      .accounts({
        pool: poolPda,
        user: wallet.publicKey,
        poolAtaA,
        poolAtaB,
        userAtaA,
        userAtaB,
        tokenProgram: TOKEN_PROGRAM_ID,
      })
      .rpc();

    const after = await getBalances();

    console.log("\nBUY operation");
    console.log("Before:", before);
    console.log("After:", after);
  });

  it("Performs sell (send A → receive B)", async () => {
    const before = await getBalances();

    await program.methods
      .sell(new anchor.BN(50_000_000)) // 0.05 A
      .accounts({
        pool: poolPda,
        user: wallet.publicKey,
        poolAtaA,
        poolAtaB,
        userAtaA,
        userAtaB,
        tokenProgram: TOKEN_PROGRAM_ID,
      })
      .rpc();

    const after = await getBalances();

    console.log("\nSELL operation");
    console.log("Before:", before);
    console.log("After:", after);
  });
});
