// rea decompile_all
// name: FUN_0045cf90
// address: 0x45cf90
// body: available
// range: 0x45cf90-0x45d07b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045cf90(void)

{
  int *piVar1;
  byte bVar2;
  int in_ECX;
  
  FUN_00401450();
  *(float *)(in_ECX + 0x1d0) = *(float *)(in_ECX + 0x1d0) * 0.98;
  *(float *)(in_ECX + 0x1d4) = *(float *)(in_ECX + 0x1d4) * 0.98;
  if ((*(char *)(in_ECX + 0x250) == '\0') || (0x14 < *(uint *)(in_ECX + 0x25c))) {
    *(undefined4 *)(in_ECX + 0x24c) = 0;
  }
  *(int *)(in_ECX + 0x25c) = *(int *)(in_ECX + 0x25c) + 1;
  if ((*(uint *)(in_ECX + 0x264) != 0) && (*(uint *)(in_ECX + 0x264) < *(uint *)(in_ECX + 0x25c))) {
    piVar1 = (int *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x80);
    *piVar1 = *piVar1 + -1;
    *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
    return;
  }
  if (*(float *)(in_ECX + 0x220) < 0.1) {
    *(undefined4 *)(in_ECX + 0x220) = 0;
  }
  bVar2 = *(byte *)(*(int *)(in_ECX + 0x70) + 0x178);
  if (((bVar2 & 2) != 0) && (((bVar2 & 1) == 0 || (0.0 < *(float *)(in_ECX + 0x10))))) {
    *(undefined1 *)(in_ECX + 0x250) = 0;
    return;
  }
  *(float *)(in_ECX + 0x1d0) = *(float *)(in_ECX + 0x254) + *(float *)(in_ECX + 0x1d0);
  *(float *)(in_ECX + 0x1d4) = *(float *)(in_ECX + 600) + *(float *)(in_ECX + 0x1d4);
  *(undefined1 *)(in_ECX + 0x250) = 0;
  return;
}

