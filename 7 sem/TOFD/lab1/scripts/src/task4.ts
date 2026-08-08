import { clusterApiUrl, Connection, sendAndConfirmTransaction, SystemProgram, Transaction } from "@solana/web3.js"
import { loadWallet } from "./utils/loadWallet.ts"

const task = async () => {
    const connection = new Connection(clusterApiUrl('devnet'), 'confirmed')
    // const connection = new Connection('http://localhost:8899', 'confirmed';

    const fromWallet = loadWallet('my-wallet-task1.json')
    const toWallet = loadWallet('receiver-wallet-task3.json')

    const oldSenderBalance = await connection.getBalance(fromWallet.publicKey);
    const oldReceiverBalance = await connection.getBalance(toWallet.publicKey);

    const senderBalance = await connection.getBalance(fromWallet.publicKey)

    if (senderBalance - 5000 <= 0) {
        console.log('Not enough money to pay commission')
        return 
    }

    const amount = senderBalance - 5000

    console.log("Old sender Balance:", `${oldSenderBalance}`);
    console.log("Old receiver Balance:", `${oldReceiverBalance}`);

    const transferInstruction = SystemProgram.transfer({
        fromPubkey: fromWallet.publicKey,
        toPubkey: toWallet.publicKey,
        lamports: amount
    });

    const transaction = new Transaction().add(transferInstruction);

    await sendAndConfirmTransaction(
        connection,
        transaction,
        [fromWallet]
    );

    const newSenderBalance = await connection.getBalance(fromWallet.publicKey);
    const newReceiverBalance = await connection.getBalance(toWallet.publicKey);

    console.log("New sender Balance:", `${newSenderBalance}`);
    console.log("New receiver Balance:", `${newReceiverBalance}`);
}

task()