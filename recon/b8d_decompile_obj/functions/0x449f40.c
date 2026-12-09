// rea decompile_all
// name: FUN_00449f40
// address: 0x449f40
// body: available
// range: 0x449f40-0x44a204 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x44a200 to 0x408410 FUN_00408410 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00449f40(undefined2 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  switch(param_1) {
  case 0x70:
    FUN_00434d50(param_2);
    return 1;
  case 0x71:
    FUN_00434d50(param_2);
    return 1;
  default:
    uVar1 = FUN_00408410();
    return uVar1;
  case 0x73:
    break;
  case 0x74:
    goto LAB_00449f81;
  case 0x75:
    FUN_00434d50(param_2);
    return 1;
  case 0x77:
    FUN_00429a60(param_2);
    return 1;
  case 0x78:
    FUN_00429a60(param_2);
    return 1;
  case 0x79:
    FUN_00429a60(param_2);
    return 1;
  case 0x7a:
    FUN_00429a60(param_2);
    return 1;
  case 0x7b:
    FUN_00429a60(param_2);
    return 1;
  case 0x7c:
    FUN_00434d50(param_2);
    return 1;
  case 0x7d:
    FUN_00434d50(param_2);
    return 1;
  case 0x7e:
    FUN_00434d50(param_2);
    return 1;
  case 0x7f:
    FUN_00434d50(param_2);
    return 1;
  case 0x80:
    FUN_00434d50(param_2);
    return 1;
  case 0x81:
    FUN_00434d50(param_2);
    return 1;
  case 0x82:
    FUN_00405fd0(param_2);
    return 1;
  case 0x83:
    FUN_004376e0(param_2);
    return 1;
  case 0x84:
    FUN_00429420(param_2);
    return 1;
  case 0x85:
    FUN_00434d50(param_2);
    return 1;
  case 0x86:
    FUN_00434d50(param_2);
    return 1;
  case 0x87:
    break;
  case 0x91:
LAB_00449f81:
    FUN_00405fd0(param_2);
    return 1;
  }
  FUN_00405fd0(param_2);
  return 1;
}

