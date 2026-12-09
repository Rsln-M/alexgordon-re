// rea decompile_all
// name: FUN_00498720
// address: 0x498720
// body: available
// range: 0x498720-0x49898f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00498720(void)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int in_ECX;
  float10 fVar7;
  float10 fVar8;
  float10 fVar9;
  
  fVar2 = ((float)*(int *)(*(int *)(in_ECX + 0x60) + 0x24) * *(float *)(in_ECX + 0xe8)) /
          (float)*(int *)(*(int *)(in_ECX + 0xe0) + 0x24);
  fVar3 = ((float)*(int *)(*(int *)(in_ECX + 0x60) + 0x28) * *(float *)(in_ECX + 0xec)) /
          (float)*(int *)(*(int *)(in_ECX + 0xe0) + 0x28);
  fVar7 = (float10)FUN_005def00();
  fVar8 = (float10)FUN_005dedd0();
  if (ABS((float)fVar7) <= 0.001) {
    fVar4 = 0.0;
  }
  else {
    iVar1 = *(int *)(in_ECX + 0xf0);
    fVar9 = (float10)FUN_005deb4a();
    fVar4 = ((float)fVar9 * (float)fVar7) / (float)iVar1;
  }
  if (ABS((float)fVar8) <= 0.001) {
    fVar5 = 0.0;
  }
  else {
    iVar1 = *(int *)(in_ECX + 0xf0);
    fVar7 = (float10)FUN_005deb4a();
    fVar5 = ((float)fVar7 * (float)fVar8) / (float)iVar1;
  }
  FUN_004d2860();
  FUN_004d2c50(*(undefined4 *)(in_ECX + 0x20),*(undefined4 *)(in_ECX + 0x24));
  FUN_004d2860();
  FUN_004d2810();
  fVar6 = fVar5 + fVar3 * 2.0;
  if (*(int *)(in_ECX + 0xe4) == 0) {
    FUN_004d48d0(*(undefined4 *)(in_ECX + 0xe0),(float)*(int *)(in_ECX + 0x20),
                 (float)*(int *)(in_ECX + 0x24),(float)*(int *)(*(int *)(in_ECX + 0x60) + 0x24),
                 (float)*(int *)(*(int *)(in_ECX + 0x60) + 0x28),fVar2 + fVar4,fVar5 + fVar3,
                 fVar4 + fVar2 * 2.0,fVar6);
    FUN_004d2860();
    return;
  }
  FUN_004d47e0(*(undefined4 *)(in_ECX + 0x20),*(undefined4 *)(in_ECX + 0x24),
               *(undefined4 *)(in_ECX + 0xe0),fVar2 + fVar4,fVar5 + fVar3,fVar4 + fVar2 * 2.0,fVar6)
  ;
  FUN_004d2860();
  return;
}

