// rea decompile_all
// name: FUN_00429420
// address: 0x429420
// body: available
// range: 0x429420-0x42946b inclusive
// range: 0x429470-0x4294b9 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00429420(char param_1)

{
  char *pcVar1;
  char in_AL;
  ulong uVar2;
  char *pcVar3;
  int *unaff_ESI;
  ulong *unaff_EDI;
  
  if (param_1 == '\0') {
    if (in_AL == '\0') {
      FUN_00401190(*unaff_EDI);
      return;
    }
    _sprintf(&DAT_0062b628,"%u");
    pcVar1 = &DAT_0062b628;
    do {
      pcVar3 = pcVar1;
      pcVar1 = pcVar3 + 1;
    } while (*pcVar3 != '\0');
    FUN_00401030(&DAT_0062b628,pcVar3 + -0x62b628,1);
    return;
  }
  if (in_AL == '\0') {
    *unaff_EDI = *(ulong *)(unaff_ESI[1] + *unaff_ESI);
    unaff_ESI[1] = unaff_ESI[1] + 4;
    return;
  }
  _param_1 = (char *)(unaff_ESI[1] + *unaff_ESI);
  uVar2 = _strtoul(_param_1,(char **)&param_1,0);
  *unaff_EDI = uVar2;
  unaff_ESI[1] = (int)_param_1 - *unaff_ESI;
  return;
}

