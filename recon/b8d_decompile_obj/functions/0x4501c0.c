// rea decompile_all
// name: FUN_004501c0
// address: 0x4501c0
// body: available
// range: 0x4501c0-0x450247 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_004501c0(undefined4 param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int *in_ECX;
  
  if ((param_4 != '\0') && (piVar1 = (int *)in_ECX[1], (int *)in_ECX[1] != (int *)0x0)) {
    do {
      piVar2 = piVar1;
      piVar1 = (int *)piVar2[1];
    } while ((int *)piVar2[1] != (int *)0x0);
    if (piVar2 != in_ECX) {
      (**(code **)(*piVar2 + 0x94))(param_1,param_2,param_3,1);
      uVar3 = FUN_004086f0("BREAK_SURFACE",0x3f800000);
      return uVar3 & 0xffffff00;
    }
  }
  in_ECX[0x70] = in_ECX[0x70] + -1;
  uVar3 = (in_ECX[0x70] * 500) / 3;
  in_ECX[0x71] = 500 - uVar3;
  return uVar3 & 0xffffff00;
}

