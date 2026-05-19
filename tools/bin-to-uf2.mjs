import { readFile, writeFile } from 'node:fs/promises';

const [input, output] = process.argv.slice(2);

if (!input || !output) {
  console.error('Usage: node tools/bin-to-uf2.mjs <input.bin> <output.uf2>');
  process.exit(1);
}

const UF2_MAGIC_START0 = 0x0a324655;
const UF2_MAGIC_START1 = 0x9e5d5157;
const UF2_MAGIC_END = 0x0ab16f30;
const UF2_FLAG_FAMILY_ID = 0x00002000;
const SAMD51_FAMILY_ID = 0x55114460;
const APP_START_ADDRESS = 0x4000;
const PAYLOAD_SIZE = 256;

const bin = await readFile(input);
const blockCount = Math.ceil(bin.length / PAYLOAD_SIZE);
const blocks = [];

for (let blockNumber = 0; blockNumber < blockCount; blockNumber += 1) {
  const block = Buffer.alloc(512, 0);
  const sourceStart = blockNumber * PAYLOAD_SIZE;
  const sourceEnd = Math.min(sourceStart + PAYLOAD_SIZE, bin.length);

  block.writeUInt32LE(UF2_MAGIC_START0, 0);
  block.writeUInt32LE(UF2_MAGIC_START1, 4);
  block.writeUInt32LE(UF2_FLAG_FAMILY_ID, 8);
  block.writeUInt32LE(APP_START_ADDRESS + sourceStart, 12);
  block.writeUInt32LE(PAYLOAD_SIZE, 16);
  block.writeUInt32LE(blockNumber, 20);
  block.writeUInt32LE(blockCount, 24);
  block.writeUInt32LE(SAMD51_FAMILY_ID, 28);
  bin.copy(block, 32, sourceStart, sourceEnd);
  block.writeUInt32LE(UF2_MAGIC_END, 508);

  blocks.push(block);
}

await writeFile(output, Buffer.concat(blocks));
console.log(`Wrote ${output} (${blockCount} UF2 blocks)`);
