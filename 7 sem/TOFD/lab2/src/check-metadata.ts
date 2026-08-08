import { Connection, PublicKey, clusterApiUrl } from "@solana/web3.js";
import { Metaplex } from "@metaplex-foundation/js";

const connection = new Connection(clusterApiUrl("devnet"));
const metaplex = Metaplex.make(connection);

(async () => {
  const mint = new PublicKey("CL3WfJYAVcF7UGgsAWcYe3NjLtFqAdaAwbRHvx4FhZi3");

  const nft = await metaplex.nfts().findByMint({ mintAddress: mint });

  console.log("Name:", nft.name);
  console.log("Symbol:", nft.symbol);
  console.log("URI:", nft.uri);
})();
