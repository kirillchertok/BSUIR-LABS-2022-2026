import { Keypair } from "@solana/web3.js"
import * as fs from 'fs'
import * as path from 'path';


const wallet = Keypair.generate()

const publicKey = wallet.publicKey.toString()
const secretKey = Array.from(wallet.secretKey).toString();

console.log("Public key:", publicKey)
console.log("Secret key:", secretKey)

const walletData = {
    publicKey,
    secretKey,
    createdAt: new Date().toISOString()
  };
  
const filePath = path.join(process.cwd(), "test-wallet.json")
fs.writeFileSync(filePath, JSON.stringify(walletData, null, 2))