import { Connection, clusterApiUrl } from '@solana/web3.js'
import { PythHttpClient, getPythProgramKeyForCluster } from '@pythnetwork/client'

async function main() {
    const connection = new Connection(clusterApiUrl('devnet'))
    const pythPublicKey = getPythProgramKeyForCluster('devnet')
    const pythClient = new PythHttpClient(connection, pythPublicKey)

    const data = await pythClient.getData()
    const symbols = ['Crypto.SOL/USD', 'Crypto.BTC/USD', 'Crypto.ETH/USD']

    for (const s of symbols) {
        const priceInfo = data.productPrice.get(s)
        if (priceInfo?.aggregate.price) {
        console.log(`${s}: $${priceInfo.aggregate.price} (±${priceInfo.aggregate.confidence})`)
        } else {
        console.log(`${s}: not available`)
        }
    }
}

main().catch(console.error)
