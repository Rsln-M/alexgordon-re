// rea decompile_all
// name: FUN_00434bb0
// address: 0x434bb0
// body: available
// range: 0x434bb0-0x434d1f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x434d1b to 0x408410 FUN_00408410 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00434bb0(undefined2 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  switch(param_1) {
  case 0x4f:
    FUN_00405fd0(param_2);
    return 1;
  case 0x50:
    FUN_00434d50(param_2);
    return 1;
  case 0x51:
    FUN_00434d50(param_2);
    return 1;
  case 0x52:
    break;
  case 0x53:
    FUN_00408970(param_2);
    return 1;
  case 0x54:
    FUN_00408970(param_2);
    return 1;
  case 0x55:
    break;
  case 0x56:
    FUN_00408970(param_2);
    return 1;
  case 0x57:
    FUN_00408970(param_2);
    return 1;
  case 0x58:
    break;
  case 0x59:
    FUN_00408970(param_2);
    return 1;
  case 0x5a:
    FUN_00408970(param_2);
    return 1;
  default:
    uVar1 = FUN_00408410();
    return uVar1;
  }
  FUN_00408970(param_2);
  return 1;
}

