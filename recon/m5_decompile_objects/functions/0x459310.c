// rea decompile_all
// name: FUN_00459310
// address: 0x459310
// body: available
// range: 0x459310-0x459447 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00459310(void)

{
  int iVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int in_ECX;
  
  *(int *)(in_ECX + 0x1d8) = *(int *)(in_ECX + 0x1d8) + 10;
  *(float *)(in_ECX + 0xc) = *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc);
  *(float *)(in_ECX + 0x10) = *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10);
  iVar1 = *(int *)(in_ECX + 0x70);
  iVar2 = *(int *)(in_ECX + 0x28);
  fVar5 = (float)*(int *)(iVar1 + 0x80) * 0.5;
  fVar4 = (float)*(int *)(iVar1 + 0x100) * 0.5;
  fVar3 = ((fVar5 - fVar4) * *(float *)(iVar2 + 0x1c0) + (float)*(int *)(iVar1 + 0x100)) - fVar4;
  fVar6 = (float)*(int *)(iVar1 + 0x84) * 0.5;
  fVar7 = (float)*(int *)(iVar1 + 0x104) * 0.5;
  fVar8 = ((fVar6 - fVar7) * *(float *)(iVar2 + 0x1c4) + (float)*(int *)(iVar1 + 0x104)) - fVar7;
  fVar4 = *(float *)(iVar2 + 0x1c0) * (fVar4 - fVar5) - fVar4;
  fVar7 = *(float *)(iVar2 + 0x1c4) * (fVar7 - fVar6) - fVar7;
  fVar5 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
  if (*(float *)(in_ECX + 0x1c0) <= 0.0) {
    if (fVar4 <= fVar5 + *(float *)(in_ECX + 0x1c)) goto LAB_004593fc;
    fVar4 = fVar3 - *(float *)(in_ECX + 0x14);
  }
  else {
    if (fVar5 <= fVar3) goto LAB_004593fc;
    fVar4 = fVar4 - *(float *)(in_ECX + 0x1c);
  }
  *(float *)(in_ECX + 0xc) = fVar4;
LAB_004593fc:
  fVar3 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
  if (*(float *)(in_ECX + 0x1c4) <= 0.0) {
    if (fVar3 + *(float *)(in_ECX + 0x20) < fVar7) {
      *(float *)(in_ECX + 0x10) = fVar8 - *(float *)(in_ECX + 0x18);
    }
  }
  else if (fVar8 < fVar3) {
    *(float *)(in_ECX + 0x10) = fVar7 - *(float *)(in_ECX + 0x20);
    return;
  }
  return;
}

