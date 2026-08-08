import { clusterApiUrl, Connection, Keypair, LAMPORTS_PER_SOL, PublicKey, sendAndConfirmTransaction, SystemProgram, Transaction } from "@solana/web3.js"
import { loadWallet } from "./utils/loadWallet.ts"

const task = async () => {
    const amountStr = process.argv[2]

    if (!amountStr) {
        console.log('Add amount of SOL: npm run task-3 <amount>')
        return
    }

    const amount = parseFloat(amountStr) * LAMPORTS_PER_SOL;

    const connection = new Connection(clusterApiUrl('devnet'), 'confirmed')
    // const connection = new Connection('http://localhost:8899', 'confirmed';

    const fromWallet = loadWallet('my-wallet-task1.json')
    const toWallet = loadWallet('receiver-wallet-task3.json')

    const oldSenderBalance = await connection.getBalance(fromWallet.publicKey);
    const oldReceiverBalance = await connection.getBalance(toWallet.publicKey);

    console.log("Old sender Balance:", `${oldSenderBalance}`);
    console.log("Old receiver Balance:", `${oldReceiverBalance}`);

    const transferInstruction = SystemProgram.transfer({
        fromPubkey: fromWallet.publicKey,
        toPubkey: toWallet.publicKey,
        lamports: amount
    });

    const transaction = new Transaction().add(transferInstruction);

    const transactionSignature = await sendAndConfirmTransaction(
        connection,
        transaction,
        [fromWallet]
    );

    console.log("Transaction Signature:", `${transactionSignature}`);

    const newSenderBalance = await connection.getBalance(fromWallet.publicKey);
    const newReceiverBalance = await connection.getBalance(toWallet.publicKey);

    console.log("New sender Balance:", `${newSenderBalance}`);
    console.log("New receiver Balance:", `${newReceiverBalance}`);
}

task()