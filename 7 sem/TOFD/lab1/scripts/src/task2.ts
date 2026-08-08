import { clusterApiUrl, Connection, LAMPORTS_PER_SOL } from "@solana/web3.js"
import { loadWallet } from "./utils/loadWallet.ts"

const task = async () => {
    const wallet = loadWallet('my-wallet-task1.json')

    const connection = new Connection(clusterApiUrl('devnet'), 'confirmed')
    // const connection = new Connection('http://localhost:8899', 'confirmed';
    const publicKey = wallet.publicKey

    const oldBalance = await connection.getBalance(publicKey)
    console.log(`Old balance ${oldBalance / LAMPORTS_PER_SOL} SOL`);

    const signature = await connection.requestAirdrop(publicKey, 0.1 * LAMPORTS_PER_SOL)
    await connection.confirmTransaction(signature, 'confirmed')
    
    const newBalance = await connection.getBalance(publicKey)
    console.log(`New balance ${newBalance / LAMPORTS_PER_SOL} SOL`);
}

task()