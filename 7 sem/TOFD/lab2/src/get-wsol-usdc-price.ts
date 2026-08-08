import { Connection, clusterApiUrl } from '@solana/web3.js'
import { Raydium } from '@raydium-io/raydium-sdk-v2'
import fs from 'fs'

const WSOL_MINT = 'So11111111111111111111111111111111111111112'
const USDC_MINT = 'EPjFWdd5AufqSSqeM2qN1xzybapC8G4wEGGkZwyTDt1v'

async function main() {
  const connection = new Connection(clusterApiUrl('mainnet-beta'), 'confirmed')
  const raydium = await Raydium.load({
    connection,
    cluster: 'mainnet',
    disableFeatureCheck: true,
    disableLoadToken: true,
  })

  const pools = await raydium.api.fetchPoolByMints({
    mint1: WSOL_MINT,
    mint2: USDC_MINT,
  })
  if (pools.count === 0) throw new Error('No WSOL/USDC pool found')

  const pool = pools.data[0]
  if (!pool) throw new Error('Error with data')
  const wsolPriceInUSDC = pool.price

  console.log(`WSOL/USDC: $${wsolPriceInUSDC}`)

  fs.writeFileSync('price.json', JSON.stringify({ wsolPriceInUSDC }, null, 2))
}

main().catch(console.error)
