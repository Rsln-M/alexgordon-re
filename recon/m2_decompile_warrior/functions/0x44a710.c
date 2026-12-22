// rea decompile_all
// name: FUN_0044a710
// address: 0x44a710
// body: available
// range: 0x44a710-0x44a79d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_0044a710(void)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  int unaff_ESI;
  
  iVar1 = *(int *)(unaff_ESI + 0x2d8);
  uVar2 = (uint)(*(int *)(iVar1 + 0x48) != 0);
  if (*(int *)(iVar1 + 100) != 0) {
    uVar2 = uVar2 + 1;
  }
  if (*(int *)(iVar1 + 0x80) != 0) {
    uVar2 = uVar2 + 1;
  }
  if (*(int *)(iVar1 + 0x9c) != 0) {
    uVar2 = uVar2 + 1;
  }
  if (uVar2 != 0) {
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    iVar1 = (int)((DAT_00628aec >> 0x10 & 0x7fffU) * uVar2) >> 0xf;
    iVar4 = 0;
    piVar3 = (int *)(*(int *)(unaff_ESI + 0x2d8) + 0x48);
    do {
      if (*piVar3 != 0) {
        if (iVar1 < 1) {
          return iVar4;
        }
        iVar1 = iVar1 + -1;
      }
      iVar4 = iVar4 + 1;
      piVar3 = piVar3 + 7;
    } while (iVar4 < 4);
  }
  return -1;
}

