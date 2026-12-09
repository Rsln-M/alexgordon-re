// rea decompile_all
// name: FUN_00443670
// address: 0x443670
// body: available
// range: 0x443670-0x4436be inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x44369a to 0x443740 FUN_00443740 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x4436a1 to 0x4437a0 FUN_004437a0 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x4436a6 to 0x4438a0 FUN_004438a0 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Ghidra Listing reports a terminal call at 0x4436b9 to 0x443770 FUN_00443770 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00443670(void)

{
  int in_EAX;
  
  switch(*(undefined4 *)(in_EAX + 600)) {
  case 0:
    FUN_004438a0();
    return;
  case 1:
    goto switchD_0044367b_caseD_1;
  case 2:
  case 3:
    if (*(int *)(*(int *)(in_EAX + 0x284) + 0x48) != 0) {
      FUN_00443770();
      return;
    }
LAB_0044369a:
    FUN_00443740();
    return;
  case 4:
  case 5:
  case 6:
    if ((*(short *)(in_EAX + 0x228) != 0) && (*(int *)(*(int *)(in_EAX + 0x284) + 100) != 0))
    goto LAB_0044369a;
switchD_0044367b_caseD_1:
    FUN_004437a0();
    return;
  default:
    return;
  }
}

