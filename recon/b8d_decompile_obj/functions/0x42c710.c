// rea decompile_all
// name: FUN_0042c710
// address: 0x42c710
// body: available
// range: 0x42c710-0x42c768 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c710(void)

{
  uint uVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 *unaff_EBX;
  int unaff_ESI;
  undefined1 local_c [12];
  
  uVar1 = *(uint *)(unaff_ESI + 4);
  if ((uVar1 != 0) &&
     ((uint)((int)(*(int *)(unaff_ESI + 8) - uVar1) >> 2) <
      (uint)((int)(*(int *)(unaff_ESI + 0xc) - uVar1) >> 2))) {
    puVar2 = *(undefined4 **)(unaff_ESI + 8);
    *puVar2 = *unaff_EBX;
    *(undefined4 **)(unaff_ESI + 8) = puVar2 + 1;
    return;
  }
  uVar3 = *(uint *)(unaff_ESI + 8);
  if (uVar3 < uVar1) {
    FUN_005c393c();
  }
  FUN_0042c770(local_c,unaff_EBX,unaff_ESI,uVar3);
  return;
}

