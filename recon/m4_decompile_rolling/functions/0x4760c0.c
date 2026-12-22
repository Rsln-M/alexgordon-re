// rea decompile_all
// name: FUN_004760c0
// address: 0x4760c0
// body: available
// range: 0x4760c0-0x476115 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004760c0(void)

{
  float fVar1;
  undefined2 extraout_var;
  uint3 uVar2;
  int *in_ECX;
  int unaff_ESI;
  float local_8 [2];
  
  (**(code **)(*in_ECX + 0x70))();
  fVar1 = *(float *)(unaff_ESI + 0x1d0) * ((float)local_8 - *(float *)(unaff_ESI + 0xc)) +
          *(float *)(unaff_ESI + 0x1d4) * (local_8[0] - *(float *)(unaff_ESI + 0x10));
  uVar2 = (uint3)(CONCAT22(extraout_var,
                           (ushort)(fVar1 < 0.0) << 8 | (ushort)NAN(fVar1) << 10 |
                           (ushort)(fVar1 == 0.0) << 0xe) >> 8);
  if (fVar1 < 0.0 || (fVar1 == 0.0) != 0) {
    return (uint)uVar2 << 8;
  }
  return CONCAT31(uVar2,1);
}

