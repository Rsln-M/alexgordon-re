// rea decompile_all
// name: FUN_00460b00
// address: 0x460b00
// body: available
// range: 0x460b00-0x460b64 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00460b00(int param_1,int param_2,int param_3)

{
  int in_EAX;
  int iVar1;
  int iVar2;
  int in_EDX;
  int iVar3;
  int unaff_EBX;
  int iVar4;
  
  iVar4 = param_3;
  iVar3 = in_EDX + (param_1 * in_EAX + unaff_EBX) * 4;
  iVar1 = 0;
  param_3 = 0;
  if (param_1 < iVar4) {
    iVar4 = iVar4 - param_1;
    do {
      if (unaff_EBX < param_2) {
        iVar2 = param_2 - unaff_EBX;
        param_3 = param_3 + iVar2;
        do {
          iVar1 = iVar1 + (uint)*(byte *)(iVar3 + 3);
          iVar3 = iVar3 + 4;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      iVar3 = iVar3 + ((unaff_EBX - param_2) + in_EAX) * 4;
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  return iVar1 / param_3;
}

