// rea decompile_all
// name: FUN_00450100
// address: 0x450100
// body: available
// range: 0x450100-0x450135 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00450100(void)

{
  float fVar1;
  int iVar2;
  int in_EAX;
  uint3 uVar3;
  
  iVar2 = *(int *)(in_EAX + 0x2d8);
  fVar1 = *(float *)(iVar2 + 0x2a0);
  uVar3 = (uint3)(CONCAT22((short)((uint)in_EAX >> 0x10),
                           (ushort)(0.0 < fVar1) << 8 | (ushort)NAN(fVar1) << 10 |
                           (ushort)(fVar1 == 0.0) << 0xe) >> 8);
  if (((0.0 < fVar1) && (*(int *)(iVar2 + 0x29c) != 0)) &&
     ((*(int *)(iVar2 + 0x1b4) != 0 || (*(int *)(iVar2 + 0x1d0) != 0)))) {
    return CONCAT31(uVar3,1);
  }
  return (uint)uVar3 << 8;
}

