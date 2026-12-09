// rea decompile_all
// name: FUN_00435750
// address: 0x435750
// body: available
// range: 0x435750-0x43598c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00435750(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  int in_EAX;
  float *in_ECX;
  float *in_EDX;
  
  fVar1 = *(float *)(in_EAX + 0x14) + *(float *)(in_EAX + 0xc);
  fVar3 = *(float *)(in_EAX + 0x18) + *(float *)(in_EAX + 0x10);
  fVar2 = *(float *)(in_EAX + 0x1c) + fVar1;
  fVar4 = *(float *)(in_EAX + 0x20) + fVar3;
  fVar5 = _DAT_0062f548 * *(float *)(*(int *)(in_EAX + 0x28) + 0x1c0);
  fVar6 = (fVar1 - fVar5) + _DAT_00628aac + _DAT_0062f550;
  fVar8 = _DAT_0062f54c * *(float *)(*(int *)(in_EAX + 0x28) + 0x1c4);
  fVar9 = (fVar3 - fVar8) + _DAT_00628ab0 + _DAT_0062f554;
  fVar7 = (fVar2 - fVar5) + _DAT_00628aac + _DAT_0062f550;
  fVar10 = (fVar3 - fVar8) + _DAT_00628ab0 + _DAT_0062f554;
  fVar2 = (fVar2 - fVar5) + _DAT_00628aac + _DAT_0062f550;
  fVar11 = (fVar4 - fVar8) + _DAT_00628ab0 + _DAT_0062f554;
  fVar1 = (fVar1 - fVar5) + _DAT_00628aac + _DAT_0062f550;
  fVar3 = (fVar4 - fVar8) + _DAT_00628ab0 + _DAT_0062f554;
  *in_EDX = fVar6;
  in_EDX[1] = fVar9;
  in_ECX[1] = fVar9;
  *in_ECX = fVar6;
  if (*in_EDX <= fVar7) {
    if (fVar6 < fVar7) {
      *in_ECX = fVar7;
    }
  }
  else {
    *in_EDX = fVar7;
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
  if (in_EDX[1] <= fVar11) {
    if (in_ECX[1] < fVar11) {
      in_ECX[1] = fVar11;
    }
  }
  else {
    in_EDX[1] = fVar11;
  }
  if (*in_EDX <= fVar1) {
    if (*in_ECX < fVar1) {
      *in_ECX = fVar1;
    }
  }
  else {
    *in_EDX = fVar1;
  }
  if (in_EDX[1] <= fVar3) {
    if (in_ECX[1] < fVar3) {
      in_ECX[1] = fVar3;
    }
  }
  else {
    in_EDX[1] = fVar3;
  }
  *in_ECX = *in_ECX - *in_EDX;
  in_ECX[1] = in_ECX[1] - in_EDX[1];
  return;
}

