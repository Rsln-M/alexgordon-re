// rea decompile_all
// name: FUN_0041ce90
// address: 0x41ce90
// body: available
// range: 0x41ce90-0x41ceca inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0041ce90(void)

{
  byte bVar1;
  int iVar2;
  float fVar3;
  uint uVar4;
  int in_ECX;
  
  iVar2 = *(int *)(in_ECX + 0x70);
  bVar1 = *(byte *)(iVar2 + 0x178);
  uVar4 = CONCAT31((int3)((uint)iVar2 >> 8),bVar1);
  if ((bVar1 & 2) == 0) {
LAB_0041cec8:
    return uVar4 & 0xffffff00;
  }
  if ((bVar1 & 1) != 0) {
    fVar3 = *(float *)(in_ECX + 0x1cc) * 0.5 +
            *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10);
    uVar4 = CONCAT22((short)((uint)iVar2 >> 0x10),
                     (ushort)(fVar3 < 0.0) << 8 | (ushort)NAN(fVar3) << 10 |
                     (ushort)(fVar3 == 0.0) << 0xe);
    if (fVar3 < 0.0 || (fVar3 == 0.0) != 0) goto LAB_0041cec8;
  }
  return CONCAT31((int3)(uVar4 >> 8),1);
}

