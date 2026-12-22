// rea decompile_all
// name: FUN_0042c690
// address: 0x42c690
// body: available
// range: 0x42c690-0x42c705 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c690(void)

{
  byte *pbVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  uint *in_ECX;
  
  piVar3 = (int *)in_ECX[3];
  if (piVar3 == (int *)0x0) {
    uVar4 = 0;
  }
  else {
    uVar4 = (int)(in_ECX[4] - (int)piVar3) >> 2;
  }
  if (uVar4 < *in_ECX) {
    iVar5 = FUN_0042c660();
    FUN_0042c710();
    FUN_0042bcb0(iVar5);
    *(byte *)(iVar5 + 0x40) = *(byte *)(iVar5 + 0x40) | 1;
    return;
  }
  piVar2 = (int *)in_ECX[4];
  if (piVar2 < piVar3) {
    FUN_005c393c();
    piVar2 = (int *)in_ECX[4];
  }
  if (piVar2 <= piVar3) {
    FUN_005c393c();
  }
  iVar5 = *piVar3;
  FUN_0042bcb0(iVar5);
  pbVar1 = (byte *)(iVar5 + 0x40);
  *pbVar1 = *pbVar1 | 1;
  return;
}

