// rea decompile_all
// name: FUN_004a73d0
// address: 0x4a73d0
// body: available
// range: 0x4a73d0-0x4a74b9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a73d0(void)

{
  float fVar1;
  float fVar2;
  int in_ECX;
  int in_EDX;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(in_ECX + 0x14d0);
  if (iVar3 != in_EDX) {
    if (iVar3 != 0) {
      *(undefined1 *)(iVar3 + 0x1c3) = 0;
      *(undefined4 *)(in_ECX + 0x14d0) = 0;
    }
    *(int *)(in_ECX + 0x14d0) = in_EDX;
    if (in_EDX != 0) {
      *(undefined1 *)(in_EDX + 0x1c3) = 1;
      if (*(char *)(in_ECX + 0x1504) != '\0') {
        *(undefined1 *)(in_ECX + 0x1505) = 1;
        *(undefined1 *)(in_ECX + 0x1504) = 0;
        fVar1 = *(float *)(*(int *)(in_ECX + 0x14dc) + 0x250);
        *(float *)(in_ECX + 0x1500) = fVar1;
        iVar4 = *(int *)(*(int *)(in_ECX + 0xa8) + 0x100) / 2;
        iVar3 = *(int *)(*(int *)(in_ECX + 0xa8) + 0x80) / 2;
        fVar2 = (float)(iVar4 - iVar3);
        if ((fVar1 < fVar2) || (fVar2 = (float)(iVar3 - iVar4), fVar2 < fVar1)) {
          *(float *)(in_ECX + 0x1500) = fVar2;
          FUN_004a67d0(in_ECX);
          return;
        }
      }
      FUN_004a67d0(in_ECX);
    }
  }
  return;
}

