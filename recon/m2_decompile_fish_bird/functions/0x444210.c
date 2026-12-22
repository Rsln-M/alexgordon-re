// rea decompile_all
// name: FUN_00444210
// address: 0x444210
// body: available
// range: 0x444210-0x4442c4 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_00444210(void)

{
  short sVar1;
  int in_EAX;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = *(int *)(in_EAX + 0x284);
  if ((*(char *)(iVar2 + 400) != '\0') && (sVar1 = *(short *)(in_EAX + 0x254), sVar1 != 0)) {
    if (*(float *)(iVar2 + 0x188) == 0.0) {
      iVar4 = 0;
    }
    else if (*(float *)(iVar2 + 0x188) <= 0.0) {
      iVar4 = -1;
    }
    else {
      iVar4 = 1;
    }
    uVar3 = (int)sVar1 >> 0x1f;
    iVar2 = FUN_004411e0((float)(int)(((int)sVar1 ^ uVar3) - uVar3),
                         (float)*(ushort *)(iVar2 + 0x192));
    if (iVar2 == iVar4 * ((uint)(0 < sVar1) * 2 + -1)) {
      return 1;
    }
  }
  return 0;
}

