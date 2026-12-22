// rea decompile_all
// name: FUN_0042b2d0
// address: 0x42b2d0
// body: available
// range: 0x42b2d0-0x42b3ab inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042b2d0(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  int in_ECX;
  
  DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
  *(int *)(in_ECX + 0x1c) = ((int)((DAT_00628aec >> 0x10 & 0x7fffU) * 100) >> 0xf) + 400;
  fVar1 = *(float *)(*(int *)(in_ECX + 0x2c) + 0x14);
  fVar2 = *(float *)(*(int *)(in_ECX + 0x2c) + 0xc);
  iVar4 = DAT_00628aec * 0x343fd + 0x269ec3;
  DAT_00628aec = iVar4 * 0x343fd + 0x269ec3;
  fVar3 = *(float *)(*(int *)(in_ECX + 0x2c) + 0xc);
  *(float *)(in_ECX + 0x14) =
       (float)(DAT_00628aec >> 0x10 & 0x7fff) *
       (*(float *)(*(int *)(in_ECX + 0x2c) + 0x10) - *(float *)(*(int *)(in_ECX + 0x2c) + 8)) *
       3.0517578e-05 + *(float *)(*(int *)(in_ECX + 0x2c) + 8);
  *(float *)(in_ECX + 0x18) =
       fVar3 + (float)(iVar4 >> 0x10 & 0x7fff) * (fVar1 - fVar2) * 3.0517578e-05;
  return;
}

