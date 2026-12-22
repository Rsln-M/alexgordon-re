// rea decompile_all
// name: FUN_00477cd0
// address: 0x477cd0
// body: available
// range: 0x477cd0-0x477d76 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00477cd0(int *param_1)

{
  char cVar1;
  int *in_ECX;
  undefined4 local_8;
  undefined4 local_4;
  
  if ((char)in_ECX[0x8c] != '\0') {
    if (*(short *)(param_1[0xb] + 4) == 0x3e9) {
      local_8 = 0;
      local_4 = 0;
      (**(code **)(*param_1 + 0x94))(0xbf800000,param_1,&local_8,1);
      (**(code **)(*in_ECX + 0xa8))();
      *(ushort *)(in_ECX + 0xc) = *(ushort *)(in_ECX + 0xc) & 0xfffe;
      return;
    }
    if (((short)param_1[0x1b] == 4) && (cVar1 = FUN_004760c0(), cVar1 != '\0')) {
      local_8 = 0;
      local_4 = 0;
      (**(code **)(*param_1 + 0x94))(0xbf800000,param_1,&local_8,1);
    }
  }
  return;
}

