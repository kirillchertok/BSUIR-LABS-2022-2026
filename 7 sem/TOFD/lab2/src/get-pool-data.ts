import { Connection, clusterApiUrl, PublicKey, Keypair } from '@solana/web3.js'
import { Raydium } from '@raydium-io/raydium-sdk-v2'
import bs58 from 'bs58'
import { loadKeypair } from './utils/loadKeypair.ts'

const owner = loadKeypair()
const connection = new Connection(clusterApiUrl('devnet'), 'confirmed')

async function main() {
    const raydium = await Raydium.load({
        owner,
        connection,
        cluster: 'devnet',
        disableFeatureCheck: true,
        disableLoadToken: false,
        blockhashCommitment: 'finalized',
    })

    const poolInfo = await raydium.api.fetchPoolById({
        ids: 'JAR8G9Aa3R2hhZUFUT3cyMzymHo5oMoCwDqBKPUxcPnL'
    })

    console.log(poolInfo)
}

main().catch((err) => {
  console.error(err)
  process.exit(1)
})
