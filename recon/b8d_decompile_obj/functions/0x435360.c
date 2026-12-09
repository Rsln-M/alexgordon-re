// rea decompile_all
// name: FUN_00435360
// address: 0x435360
// body: available
// range: 0x435360-0x4355d6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00435360(void)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  int in_EAX;
  float *in_ECX;
  float *in_EDX;
  
  fVar2 = *(float *)(in_EAX + 0x14) + *(float *)(in_EAX + 0xc);
  fVar4 = *(float *)(in_EAX + 0x18) + *(float *)(in_EAX + 0x10);
  fVar3 = *(float *)(in_EAX + 0x1c) + fVar2;
  iVar1 = *(int *)(in_EAX + 0x28);
  fVar5 = *(float *)(in_EAX + 0x20) + fVar4;
  fVar6 = (fVar2 - *(float *)(iVar1 + 0x1c0) * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
  fVar8 = (fVar4 - *(float *)(iVar1 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
  fVar7 = (fVar3 - *(float *)(iVar1 + 0x1c0) * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
  fVar9 = (fVar4 - *(float *)(iVar1 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
  fVar3 = (fVar3 - *(float *)(iVar1 + 0x1c0) * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
  fVar10 = (fVar5 - *(float *)(iVar1 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
  fVar2 = (fVar2 - *(float *)(iVar1 + 0x1c0) * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
  fVar4 = (fVar5 - *(float *)(iVar1 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
  *in_EDX = fVar6;
  in_EDX[1] = fVar8;
  in_ECX[1] = fVar8;
  *in_ECX = fVar6;
  if (*in_EDX <= fVar7) {
    if (fVar6 < fVar7) {
      *in_ECX = fVar7;
    }
  }
  else {
    *in_EDX = fVar7;
  }
  if (in_EDX[1] <= fVar9) {
    if (in_ECX[1] < fVar9) {
      in_ECX[1] = fVar9;
    }
  }
  else {
    in_EDX[1] = fVar9;
  }
  if (*in_EDX <= fVar3) {
    if (*in_ECX < fVar3) {
      *in_ECX = fVar3;
    }
  }
  else {
    *in_EDX = fVar3;
  }
  if (in_EDX[1] <= fVar10) {
    if (in_ECX[1] < fVar10) {
      in_ECX[1] = fVar10;
    }
  }
  else {
    in_EDX[1] = fVar10;
  }
  if (*in_EDX <= fVar2) {
    if (*in_ECX < fVar2) {
      *in_ECX = fVar2;
    }
  }
  else {
    *in_EDX = fVar2;
  }
  if (in_EDX[1] <= fVar4) {
    if (fVar4 <= in_ECX[1]) {
      *in_ECX = *in_ECX - *in_EDX;
      in_ECX[1] = in_ECX[1] - in_EDX[1];
      return;
    }
    in_ECX[1] = fVar4;
    *in_ECX = *in_ECX - *in_EDX;
    in_ECX[1] = in_ECX[1] - in_EDX[1];
    return;
  }
  in_EDX[1] = fVar4;
  *in_ECX = *in_ECX - *in_EDX;
  in_ECX[1] = in_ECX[1] - in_EDX[1];
  return;
}

