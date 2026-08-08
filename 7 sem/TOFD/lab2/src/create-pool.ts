import { Connection, PublicKey, clusterApiUrl } from '@solana/web3.js'
import BN from 'bn.js'
import {
  Raydium,
  TxVersion,
  getCpmmPdaAmmConfigId,
  DEVNET_PROGRAM_ID,
} from '@raydium-io/raydium-sdk-v2'
import { loadKeypair } from './utils/loadKeypair.ts'

const MY_TOKEN_MINT = 'CL3WfJYAVcF7UGgsAWcYe3NjLtFqAdaAwbRHvx4FhZi3'
const WSOL_MINT = 'So11111111111111111111111111111111111111112'

const owner = loadKeypair()
const connection = new Connection(clusterApiUrl('devnet'), 'confirmed')
const txVersion = TxVersion.V0

async function main() {
    const raydium = await Raydium.load({
        owner,
        connection,
        cluster: 'devnet',
        disableFeatureCheck: true,
        disableLoadToken: false,
        blockhashCommitment: 'finalized',
    })

    const mintA = await raydium.token.getTokenInfo(MY_TOKEN_MINT)
    const mintB = await raydium.token.getTokenInfo(WSOL_MINT)

    const feeConfigs = await raydium.api.getCpmmConfigs()
    if (!feeConfigs || feeConfigs.length === 0 || !feeConfigs[0]) {
        throw new Error('no cpmm fee configs')
    }
    feeConfigs.forEach((config) => {
        config.id = getCpmmPdaAmmConfigId(
        DEVNET_PROGRAM_ID.CREATE_CPMM_POOL_PROGRAM,
        config.index
        ).publicKey.toBase58()
    })
    const feeConfig = feeConfigs[0]

    const mintAAmount = new BN(400).mul(new BN(10).pow(new BN(mintA.decimals)))
    const mintBAmount = new BN(2).mul(new BN(10).pow(new BN(mintB.decimals))).div(new BN(10))

    const { execute, extInfo } = await raydium.cpmm.createPool({
        programId: DEVNET_PROGRAM_ID.CREATE_CPMM_POOL_PROGRAM,
        poolFeeAccount: DEVNET_PROGRAM_ID.CREATE_CPMM_POOL_FEE_ACC,
        mintA,
        mintB,
        mintAAmount,
        mintBAmount,
        startTime: new BN(0),
        feeConfig,
        associatedOnly: false,
        ownerInfo: {
            useSOLBalance: true,
        },
        txVersion,
    })

    await execute({ sendAndConfirm: true })
    console.log('pool keys:')
    for (const [k, v] of Object.entries(extInfo.address)) {
    if (v && typeof v['toBase58'] === 'function') {
        console.log(`  ${k}: ${v.toBase58()}`)
    } else {
        console.log(`  ${k}:`, v)
    }
    }
}

main().catch((err) => {
    console.error('error creating pool:', err)
    process.exit(1)
})
