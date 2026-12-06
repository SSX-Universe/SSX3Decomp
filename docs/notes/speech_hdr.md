# Speech banks (`.hdr`) and the SPCH library

## Where the code is

- `src/sound/speechsys.cpp` is the game side. `func_002AF960` loads `<name>.hdr` (from the headers archive, or with
  `FILE_load`), makes a `cSpeechBank` and hands the file to `SPCH_AddBank`. `cSpeechInstance::func_002B04D8` is the
  library's sample request callback: it gets an `SPCHType_SampleRequestData`, finds the bank and plays
  `sampleOffset` of that bank's `.big` (`cSpeechSys::mBigFiles`: `audio/speech.big`, then one per language) as a
  stream.
- `src/lib/spch/` is EA's speech library (SPCH), 0x3D6498-0x3DB9D8, built with SN ee-gcc 2.95.3 build 1.14
  (`compiler_versions.md`). `spchpriv.h` has the shared structs.

## Where the names come from

No SSX build has symbols for this library, so the names are from other EA games that link it:

| Source | Gives |
|---|---|
| NFS Most Wanted DWARF (`dbalatoni13/nfsmw`, `Libs/spch/dev/include/spch/spch.h`) | The public API with parameter names, `EventSpec`, `SPCHType_SampleRequestData`, `SPCHType_ExtVecs` |
| NASCAR 2005 (GC) symbol table (`mitsevox/nflstreet2`, `references/NASCAR 2005/.../symbols.tsv`) | Every function, statics included, in address order per object; mangled statics name the types (`VOXBANKHDR`, `VoxDat`, `VoxEvent`, `VoxSentence`, `VoxPhrase`, `PhrasePickInfo`, `SentencePickInfo`, `SPCHType_FollowData`) |
| FIFA 2005 (GC) linker map (same repo, `references/FIFA Soccer 2005/.../fifa_z.map`) | The object files of `libspchz.a` (spch 3.16.00): spchbank, spchdata, spchevnt, spchinit, spchpick, spchrand, spchrslv, spchrule, spchsamp |

Each name was matched to our function by its place in the file, its arguments and what it does. Struct **field**
names are ours: no source has them (except the three DWARF structs above). The C&C source releases and the
Burnout 3 symbols have no SPCH code.

SSX 3's copy is older than those (2003), so a few things differ: `iSPCH_FindEventSlot` and `iSPCH_ConstantRuleSet`
take one more argument, the bank table holds plain header pointers (4 bytes per bank, no handle), and the object
order in the link is rslv, init, bank, evnt, pick, rule, rand, samp.

### Files

| File | Range | Evidence |
|---|---|---|
| `lib/spch/spchrslv.c` | 0x3D6498-0x3D6768 | AddEventDB, RemoveEventDB, ClearMatchParmSettings are spchrslv.o in the FIFA map |
| `lib/spch/spchinit.c` | 0x3D6768-0x3D69F0 | GetSampleDataRate, Init, Deinit, InitEventRuleCallback, InitInGame are spchinit.o. `SPCH_GetExtVecs` (first here) is not in the FIFA map and follows SPCHEXT_gettick in NASCAR, so its file is a guess |
| `lib/spch/spchbank.c` | 0x3D69F0-0x3D7110 | all sixteen are spchbank.o |
| `lib/spch/spchevnt.c` | 0x3D7110-0x3D85C8 | spchevnt.o. `func_003D8028` (a channel's event count) and `func_003D8598` have no name yet |
| `lib/spch/spchpick.c` | 0x3D85C8-0x3DB040 | spchpick.o; NASCAR's order of the statics |
| `lib/spch/spchrule.c` | 0x3DB040-0x3DB4D0 | spchrule.o. `func_003DB3B8` has no name yet |
| `lib/spch/spchrand.c` | 0x3DB4D0-0x3DB838 | spchrand.o |
| `lib/spch/spchsamp.c` | 0x3DB838-0x3DB9D8 | iSPCH_GetSampleSizeData is spchsamp.o. `func_003DB978` (clears a sample-size result) and `SPCHEXT_gettick` follow it as in NASCAR, where they are one object; their file here is a guess |

## The `.hdr` file

A `.hdr` file is one `VOXBANKHDR` and is used in place (the library writes into its tail). Everything is read with
the offsets below; multi-byte header fields are little-endian, the sample offsets big-endian.

| Offset | Size | Field | Meaning |
|---|---|---|---|
| 0x0 | 2 | id | Bank id. An event's phrase names a bank by this id (`iSPCH_FindBank`) |
| 0x2 | 2 | subId | Sub-bank id, 0xFFFF when the bank has none (`iSPCH_FindSubBank`) |
| 0x4 | 1 | flags | Low nibble `n` = parameter bytes per sample; 0x80 = the bank has cycle bits |
| 0x5 | 1 | width | Number of samples |
| 0x6 | 1 | count | Length of the sample repeat queue (0 = none) |
| 0x7 | 1 | scale | Offsets are in units of `(scale + 1) * 256` bytes |
| 0x8 | 2 | end | End of the last sample, in those units |
| 0xA | 2 | limit | Number of sub-bank rows in the array bank bits, 0xFFFF = none |
| 0xC | width * (2 + n) | rows | One row per sample: a 2-byte big-endian offset, then `n` parameter bytes |

After the rows (`SLOT_DATA` in `spchpriv.h` computes the positions):

1. Padding to a 4-byte boundary, then `n` 32-bit words: the valid-parameter mask of each parameter byte
   (`BANKHDR_GetValidParmMask`; `iSPCH_BankHasValidSamples` tests a phrase's parameter against it).
2. If `flags & 0x80`, the cycle bits (`BANKHDR_GetCycleBitsAddr`): one byte, the number of cycles, then
   `(width + 7) / 8` bytes with one bit per sample. `iSPCH_SetCycleBits` sets the bits of the slice of samples that
   `gameSeed % cycles` selects, so each game session uses a different part of the bank; `SPCH_ReinitBanks` redoes it.
3. If `count != 0`, the sample repeat queue (`BANKHDR_GetSampleRepeatAddr`): one byte, the write position, then
   `count` bytes, the last samples played (0xFF = empty). `SPCH_AddBank` refuses a file whose queue isn't empty
   (position 0, all 0xFF).
4. If `limit != 0xFFFF`, the array bank bits (`BANKHDR_GetArrayBankBitsAddr`): `limit` rows of `width` bits; bit
   `row * width + sample` says the sample exists for that sub-bank row (`iSPCH_SampleExists`).

A sample row whose first byte has 0x80 set is an alias: its second byte is the number of the row that holds the
real offset. A sample's length is the next non-alias row's offset (or `end`) minus its own
(`iSPCH_GetSampleSizeData`).

Against SSX-Library's `HDRHandler`: `U1`/`U2` are id/subId, `EntryTypes` is flags (so "entry types" 0-4 are just
0-4 parameter bytes), `FileCount` is width, `PaddingCount` is the repeat queue length, `LongFileMode` is scale, `U5`
is end, and the header is always 12 bytes (the two bytes it skips for types 0 and 2 are `limit`). Each entry is the
offset first and the parameter bytes after it; the "garbage" before the 0xFF padding is the valid-parameter words
and the cycle bits.
