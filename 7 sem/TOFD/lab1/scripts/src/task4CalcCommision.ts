import { clusterApiUrl, Connection, sendAndConfirmTransaction, SystemProgram, Transaction } from "@solana/web3.js"
import { loadWallet } from "./utils/loadWallet.ts"

const task = async () => {
    const connection = new Connection(clusterApiUrl('devnet'), 'confirmed')
    // const connection = new Connection('http://localhost:8899', 'confirmed');

    const fromWallet = loadWallet('my-wallet-task1.json')
    const toWallet = loadWallet('receiver-wallet-task3.json')

    const oldSenderBalance = await connection.getBalance(fromWallet.publicKey);
    const oldReceiverBalance = await connection.getBalance(toWallet.publicKey);

    console.log("Old sender Balance:", oldSenderBalance);
    console.log("Old receiver Balance:", oldReceiverBalance);

    const { blockhash, lastValidBlockHeight } = await connection.getLatestBlockhash("finalized");

    const draftInstruction = SystemProgram.transfer({
        fromPubkey: fromWallet.publicKey,
        toPubkey: toWallet.publicKey,
        lamports: oldSenderBalance,
    });

    const draftTx = new Transaction({
        blockhash,
        lastValidBlockHeight,
        feePayer: fromWallet.publicKey,
    }).add(draftInstruction);

    const feeInfo = await connection.getFeeForMessage(draftTx.compileMessage());
    const fee = feeInfo.value ?? 0;

    if (oldSenderBalance <= fee) {
        console.log('Not enough money to pay commission');
        return;
    }

    const amount = oldSenderBalance - fee;

    const transferInstruction = SystemProgram.transfer({
        fromPubkey: fromWallet.publicKey,
        toPubkey: toWallet.publicKey,
        lamports: amount,
    });

    const transaction = new Transaction({
        blockhash,
        lastValidBlockHeight,
        feePayer: fromWallet.publicKey,
    }).add(transferInstruction);

    await sendAndConfirmTransaction(connection, transaction, [fromWallet]);

    const newSenderBalance = await connection.getBalance(fromWallet.publicKey);
    const newReceiverBalance = await connection.getBalance(toWallet.publicKey);

    console.log("New sender Balance:", newSenderBalance);
    console.log("New receiver Balance:", newReceiverBalance);
}

task();
