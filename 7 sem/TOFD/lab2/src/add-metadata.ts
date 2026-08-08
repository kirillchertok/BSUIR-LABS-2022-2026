import {
  Connection,
  PublicKey,
  Transaction,
} from "@solana/web3.js";
import {
  createCreateMetadataAccountV3Instruction,
    type DataV2,
} from "@metaplex-foundation/mpl-token-metadata";
import { loadKeypair } from "./utils/loadKeypair.ts";

const payer = loadKeypair();

const connection = new Connection("http://localhost:8899", "confirmed");

const TOKEN_METADATA_PROGRAM_ID = new PublicKey(
  "metaqbxxUerdq28cj1RbAWkYQm3ybzjb6a8bt518x1s"
);

(async () => {
    const mint = new PublicKey("CECBnzJCUZpsdLgaDzYdhiHsNWYG753mSnZeJkQXRwuo");
    const metadataUri =
      "https://blue-real-viper-357.mypinata.cloud/ipfs/bafkreifmovroazf5rgm57dqyh732vh5n72xiuatomn4dxuehawsttyp2am";

    const [metadataPDA] = PublicKey.findProgramAddressSync(
      [Buffer.from("metadata"), TOKEN_METADATA_PROGRAM_ID.toBuffer(), mint.toBuffer()],
      TOKEN_METADATA_PROGRAM_ID
    );

    const data: DataV2 = {
      name: "Poll Reward Token",
      symbol: "PRT",
      uri: metadataUri,
      sellerFeeBasisPoints: 0,
      creators: null,
      collection: null,
      uses: null,
    };

    const ix = createCreateMetadataAccountV3Instruction(
      {
        metadata: metadataPDA,
        mint,
        mintAuthority: payer.publicKey,
        payer: payer.publicKey,
        updateAuthority: payer.publicKey,
      },
      {
        createMetadataAccountArgsV3: {
          data,
          isMutable: true,
          collectionDetails: null,
        },
      }
    );

    const tx = new Transaction().add(ix);
    const sig = await connection.sendTransaction(tx, [payer], {
      skipPreflight: false,
    });

    console.log("✅ Metadata создано, tx:", sig);
    console.log("📌 Metadata PDA:", metadataPDA.toBase58());
})();
