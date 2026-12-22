// rea decompile_all
// name: thunk_FUN_00408410
// address: 0x41f3a0
// body: available
// range: 0x41f3a0-0x41f3a4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
thunk_FUN_00408410(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5
                  )

{
  char cVar1;
  int in_ECX;
  
  switch((param_1 & 0xffff) - 0x27) {
  case 0:
    FUN_004061b0(param_2);
    return 1;
  case 1:
    FUN_004061b0(param_2);
    return 1;
  case 2:
    FUN_004061b0(param_2);
    return 1;
  case 3:
    FUN_004061b0(param_2);
    return 1;
  case 4:
    FUN_004061b0(param_2);
    return 1;
  case 5:
    FUN_004061b0(param_2);
    return 1;
  case 6:
    FUN_004061b0(param_2);
    return 1;
  }
  if ((*(int *)(in_ECX + 0x2c) != 0) &&
     (cVar1 = (**(code **)**(undefined4 **)(in_ECX + 0x2c))(param_1,param_2,param_3,param_4,param_5)
     , cVar1 != '\0')) {
    return 1;
  }
  if ((((char)param_2 != '\0') && ((char)param_3 == '\0')) && (param_5 - 1U < 9)) {
    FUN_0040e6f0();
  }
  return 0;
}

