// rea decompile_all
// name: FUN_004a9730
// address: 0x4a9730
// body: available
// range: 0x4a9730-0x4a9797 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004a9730(void)

{
  int iVar1;
  int iVar2;
  int in_ECX;
  int *piVar3;
  int unaff_EBX;
  int unaff_EDI;
  
  iVar2 = 0;
  piVar3 = (int *)(in_ECX + 0xb8);
  while ((((iVar1 = piVar3[10], unaff_EDI < *(int *)(iVar1 + 0x20) ||
           (*(int *)(iVar1 + 0x28) + *(int *)(iVar1 + 0x20) <= unaff_EDI)) ||
          (unaff_EBX < *(int *)(iVar1 + 0x24))) ||
         (*(int *)(iVar1 + 0x2c) + *(int *)(iVar1 + 0x24) <= unaff_EBX))) {
    iVar1 = *piVar3;
    if (((*(int *)(iVar1 + 0x20) <= unaff_EDI) &&
        (unaff_EDI < *(int *)(iVar1 + 0x28) + *(int *)(iVar1 + 0x20))) &&
       ((*(int *)(iVar1 + 0x24) <= unaff_EBX &&
        (unaff_EBX < *(int *)(iVar1 + 0x2c) + *(int *)(iVar1 + 0x24))))) {
      return iVar2;
    }
    iVar2 = iVar2 + 1;
    piVar3 = piVar3 + 0x18;
    if (3 < iVar2) {
      return 4;
    }
  }
  return iVar2;
}

