// rea decompile_all
// name: FUN_004572d0
// address: 0x4572d0
// body: available
// range: 0x4572d0-0x4573f0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004572d0(void)

{
  float fVar1;
  undefined4 uVar2;
  int iVar3;
  int in_ECX;
  float10 fVar4;
  
  if ((0 < *(int *)(in_ECX + 0x1ec)) &&
     (iVar3 = *(int *)(in_ECX + 0x1ec) + -10, *(int *)(in_ECX + 0x1ec) = iVar3, iVar3 < 0)) {
    *(undefined4 *)(in_ECX + 0x1ec) = 0;
  }
  fVar1 = *(float *)(in_ECX + 0x1f0) * 0.95;
  *(float *)(in_ECX + 0x1f0) = fVar1;
  if (*(char *)(in_ECX + 0x1f8) == '\0') {
    fVar4 = (float10)FUN_0041f890(*(undefined4 *)(in_ECX + 500),*(undefined4 *)(in_ECX + 0x1e8));
    *(float *)(in_ECX + 0x1f0) = (float)(fVar4 * (float10)0.0020000000949949026 + (float10)fVar1);
  }
  fVar4 = (float10)FUN_005deb4a();
  *(float *)(in_ECX + 0x1e8) = (float)fVar4;
  fVar4 = (float10)FUN_0041f890((float)fVar4,0x4096cbe4);
  if (ABS((float)fVar4) < 1.5707964) {
    *(float *)(in_ECX + 0x1f0) = -*(float *)(in_ECX + 0x1f0) * 0.5;
    uVar2 = 0;
    if ((float)fVar4 < 0.0) {
      uVar2 = 0x40490fdb;
    }
    *(undefined4 *)(in_ECX + 0x1e8) = uVar2;
    return;
  }
  return;
}

