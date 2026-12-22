// rea decompile_all
// name: FUN_0047a2b0
// address: 0x47a2b0
// body: available
// range: 0x47a2b0-0x47a2dc inclusive
// range: 0x47a2e0-0x47a314 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047a2b0(void)

{
  int iVar1;
  int unaff_EBX;
  uint uVar2;
  
  FUN_00488550();
  uVar2 = 0;
  *(undefined4 *)(unaff_EBX + 0x1614) = 0;
  *(undefined4 *)(unaff_EBX + 0x1618) = 0;
  *(undefined4 *)(unaff_EBX + 0x161c) = 0;
  iVar1 = *(int *)(unaff_EBX + 0xa8);
  if (*(int *)(iVar1 + 0xac) != 0) {
    do {
      iVar1 = *(int *)(*(int *)(iVar1 + 0xa4) + uVar2 * 4);
      if (*(short *)(*(int *)(iVar1 + 0x2c) + 4) == 0xcf) {
        FUN_00488a50(iVar1 + 0x218);
      }
      iVar1 = *(int *)(unaff_EBX + 0xa8);
      uVar2 = uVar2 + 1;
    } while (uVar2 < *(uint *)(iVar1 + 0xac));
  }
  return;
}

