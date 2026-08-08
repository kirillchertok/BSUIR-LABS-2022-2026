import { Connection, clusterApiUrl } from '@solana/web3.js'
import { Raydium } from '@raydium-io/raydium-sdk-v2'
import fs from 'fs'

const MY_TOKEN_MINT = 'CL3WfJYAVcF7UGgsAWcYe3NjLtFqAdaAwbRHvx4FhZi3'
const WSOL_MINT = 'So11111111111111111111111111111111111111112'

async function main() {
    const connection = new Connection(clusterApiUrl('devnet'), 'confirmed')
    const raydium = await Raydium.load({
        connection,
        cluster: 'devnet',
        disableFeatureCheck: true,
        disableLoadToken: true,
    })

    const { wsolPriceInUSDC } = JSON.parse(fs.readFileSync('price.json', 'utf-8'))

    const myPools = await raydium.api.fetchPoolByMints({
        mint1: MY_TOKEN_MINT,
        mint2: WSOL_MINT,
    })
    if (myPools.count === 0) throw new Error('No MY_TOKEN/WSOL pool found')

    const myPool = myPools.data[0]
    if (!myPool) throw new Error('Error with data')
    let reserveMyToken, reserveWSOL

    if (myPool.mintA.address === MY_TOKEN_MINT) {
        reserveMyToken = Number(myPool.mintAmountA) / 10 ** myPool.mintA.decimals
        reserveWSOL = Number(myPool.mintAmountB) / 10 ** myPool.mintB.decimals
    } else {
        reserveMyToken = Number(myPool.mintAmountB) / 10 ** myPool.mintB.decimals
        reserveWSOL = Number(myPool.mintAmountA) / 10 ** myPool.mintA.decimals
    }

    const myTokenPriceInWSOL = reserveWSOL / reserveMyToken
    const myTokenPriceInUSDC = myTokenPriceInWSOL * wsolPriceInUSDC

    console.log(`Price ${MY_TOKEN_MINT} in USDC: $${myTokenPriceInUSDC}`)
}

main().catch(console.error)
