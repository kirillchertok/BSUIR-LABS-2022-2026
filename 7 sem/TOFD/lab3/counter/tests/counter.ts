import * as anchor from "@coral-xyz/anchor";
import { Keypair } from "@solana/web3.js";
import { assert } from "chai";

describe("counter", () => {
  const provider = anchor.AnchorProvider.env();
  anchor.setProvider(provider);
  const program = anchor.workspace.Counter; // получаем объект программы (IDL)

  const counterKeypair = Keypair.generate();

  it("initialize", async () => {
    await program.methods.initialize()
      .accounts({
        counter: counterKeypair.publicKey,
        user: provider.wallet.publicKey,
        systemProgram: anchor.web3.SystemProgram.programId,
      })
      .signers([counterKeypair])
      .rpc();
  });

  it("increment x3 and decrement x1", async () => {
    await program.methods.increment().accounts({ counter: counterKeypair.publicKey }).rpc();
    await program.methods.increment().accounts({ counter: counterKeypair.publicKey }).rpc();
    await program.methods.increment().accounts({ counter: counterKeypair.publicKey }).rpc();
    await program.methods.decrement().accounts({ counter: counterKeypair.publicKey }).rpc();

    const acc = await program.account.counter.fetch(counterKeypair.publicKey);
    console.log("count:", acc.count.toString()); // ожидаем 2
  });
});
