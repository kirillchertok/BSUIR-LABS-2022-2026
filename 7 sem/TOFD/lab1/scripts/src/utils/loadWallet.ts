import * as path from "path"
import * as fs from 'fs'
import { Keypair } from "@solana/web3.js";

interface Wallet {
    publicKey: string;
    secretKey: string;
    createdAt: string;
}

export const loadWallet = (fileName: string) => {
    const filePath = path.join(process.cwd(), fileName)

    const data: Wallet = JSON.parse(fs.readFileSync(filePath, 'utf-8'))
    const secret = new Uint8Array(data.secretKey.split(',').map((str) => Number(str)))
    const wallet = Keypair.fromSecretKey(secret)

    return wallet
}
