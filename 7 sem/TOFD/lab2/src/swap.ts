import { Connection, clusterApiUrl, Keypair } from '@solana/web3.js';
import { Raydium, CurveCalculator, TxVersion, type ApiV3PoolInfoStandardItemCpmm } from '@raydium-io/raydium-sdk-v2';
import BN from 'bn.js';
import { loadKeypair } from './utils/loadKeypair.ts';

const POOL_ID = 'JAR8G9Aa3R2hhZUFUT3cyMzymHo5oMoCwDqBKPUxcPnL';

const connection = new Connection(clusterApiUrl('devnet'), 'confirmed');
const owner = loadKeypair()

function toBN(value: any): BN {
    if (BN.isBN(value)) return value as BN;
    if (typeof value === 'bigint') return new BN(value.toString());
    if (typeof value === 'string') return new BN(value);
    if (typeof value === 'number') return new BN(Math.floor(value));
    return new BN(0);
}

function humanToBN(amountStr: string, decimals: number): BN {
    const [intPart, fracPart = ''] = amountStr.split('.');
    const frac = (fracPart + '0'.repeat(decimals)).slice(0, decimals);
    const combined = intPart + frac;
    return new BN(combined.replace(/^0+(?=\d)/, ''));
}

async function main() {
    const raydium = await Raydium.load({
      owner,
      connection,
      cluster: 'devnet',
      disableFeatureCheck: true,
      disableLoadToken: true,
      blockhashCommitment: 'finalized',
    });

    const pools = await raydium.api.fetchPoolById({ ids: POOL_ID });
    if (!pools || pools.length === 0) throw new Error('Pool not found');
    const poolInfo = pools[0] as ApiV3PoolInfoStandardItemCpmm;
    if (!poolInfo) throw new Error('There is no pool');

    const rawRpc = await raydium.cpmm.getRpcPoolInfo(POOL_ID);
    const rpcData = Array.isArray(rawRpc) ? rawRpc[0] : rawRpc;
    if (!rpcData) throw new Error('Pool RPC data not found');

    const baseIn = true;

    const decimals = baseIn ? poolInfo.mintA.decimals : poolInfo.mintB.decimals;
    const inputAmount = humanToBN('0.01', decimals);

    const inputVaultAmount = baseIn ? toBN(rpcData.baseReserve) : toBN(rpcData.quoteReserve);
    const outputVaultAmount = baseIn ? toBN(rpcData.quoteReserve) : toBN(rpcData.baseReserve);

    const cfg = rpcData.configInfo ?? {};
    const tradeFeeRateBN = toBN(cfg.tradeFeeRate ?? cfg.trade_fee_rate ?? 0);
    const creatorFeeRateBN = toBN(cfg.creatorFeeRate ?? cfg.creator_fee_rate ?? 0);
    const protocolFeeRateBN = toBN(cfg.protocolFeeRate ?? cfg.protocol_fee_rate ?? 0);
    const fundFeeRateBN = toBN(cfg.fundFeeRate ?? cfg.fund_fee_rate ?? 0);
    const isCreatorFeeOnInput = !!cfg.isCreatorFeeOnInput;

    const swapResult = CurveCalculator.swapBaseInput(
      inputAmount,
      inputVaultAmount,
      outputVaultAmount,
      tradeFeeRateBN,
      creatorFeeRateBN,
      protocolFeeRateBN,
      fundFeeRateBN,
      isCreatorFeeOnInput
    );

    const { execute } = await raydium.cpmm.swap({
      poolInfo,
      poolKeys: rpcData.poolKeys,
      inputAmount,
      swapResult,
      baseIn,
      slippage: 0.01,
      txVersion: TxVersion.V0,
    });

    const { txId } = await execute({ sendAndConfirm: true });
    console.log('txId:', txId);
}

main().catch((err) => {
    console.error('swap error:', err);
    process.exit(1);
});
