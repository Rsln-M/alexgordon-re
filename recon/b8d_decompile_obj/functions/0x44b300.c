// rea decompile_all
// name: FUN_0044b300
// address: 0x44b300
// body: available
// range: 0x44b300-0x44b356 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


ushort FUN_0044b300(void)

{
  float fVar1;
  float fVar2;
  int in_ECX;
  ushort uVar3;
  
  fVar2 = *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc);
  if (*(int *)(in_ECX + 0x2c8) == 0) {
    fVar1 = *(float *)(in_ECX + 700);
    if (fVar1 < fVar2) {
      return (ushort)(fVar1 < fVar2) << 8 | (ushort)(NAN(fVar1) || NAN(fVar2)) << 10 |
             (ushort)(fVar1 == fVar2) << 0xe;
    }
    fVar1 = *(float *)(in_ECX + 700);
  }
  else {
    fVar1 = *(float *)(in_ECX + 0x2c0);
    if (fVar1 < fVar2) {
      return (ushort)(fVar1 < fVar2) << 8 | (ushort)(NAN(fVar1) || NAN(fVar2)) << 10 |
             (ushort)(fVar1 == fVar2) << 0xe;
    }
    fVar1 = *(float *)(in_ECX + 0x2c0);
  }
  fVar2 = *(float *)(in_ECX + 0x1c8) + fVar2;
  uVar3 = (ushort)(fVar1 < fVar2) << 8 | (ushort)(NAN(fVar1) || NAN(fVar2)) << 10 |
          (ushort)(fVar1 == fVar2) << 0xe;
  if ((NAN(fVar1) || NAN(fVar2)) || fVar1 < fVar2 == (fVar1 == fVar2)) {
    return uVar3;
  }
  return CONCAT11((char)(uVar3 >> 8),1);
}

