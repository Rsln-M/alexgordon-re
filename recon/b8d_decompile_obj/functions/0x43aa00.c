// rea decompile_all
// name: FUN_0043aa00
// address: 0x43aa00
// body: available
// range: 0x43aa00-0x43abf9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043aa00(int param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  float *in_EAX;
  int iVar5;
  float *in_ECX;
  ushort uVar6;
  int iVar7;
  float10 fVar8;
  int local_18;
  int local_14;
  int local_10;
  
  fVar8 = (float10)FUN_005c3510((double)in_ECX[1]);
  iVar5 = *(int *)(param_1 + 0x1c) + (int)ROUND((float)fVar8);
  if (iVar5 < 0) {
    iVar5 = 0;
  }
  else if (iVar5 < *(int *)(param_1 + 0x14)) {
    iVar5 = iVar5 / *(int *)(param_1 + 0x24);
  }
  else {
    iVar5 = *(int *)(param_1 + 0x2c) + -1;
  }
  fVar8 = (float10)FUN_005dec60((double)*in_ECX);
  local_14 = *(int *)(param_1 + 0x18) + (int)ROUND((float)fVar8);
  if (local_14 < 0) {
    local_14 = 0;
  }
  else if (local_14 < *(int *)(param_1 + 0x10)) {
    local_14 = local_14 / *(int *)(param_1 + 0x20);
  }
  else {
    local_14 = *(int *)(param_1 + 0x28) + -1;
  }
  fVar8 = (float10)FUN_005c3510((double)in_EAX[1]);
  local_10 = *(int *)(param_1 + 0x1c) + (int)ROUND((float)fVar8);
  if (local_10 < 0) {
    local_10 = 0;
  }
  else if (local_10 < *(int *)(param_1 + 0x14)) {
    local_10 = local_10 / *(int *)(param_1 + 0x24);
  }
  else {
    local_10 = *(int *)(param_1 + 0x2c) + -1;
  }
  fVar8 = (float10)FUN_005dec60((double)*in_EAX);
  local_18 = *(int *)(param_1 + 0x18) + (int)ROUND((float)fVar8);
  if (local_18 < 0) {
    local_18 = 0;
  }
  else if (local_18 < *(int *)(param_1 + 0x10)) {
    local_18 = local_18 / *(int *)(param_1 + 0x20);
  }
  else {
    local_18 = *(int *)(param_1 + 0x28) + -1;
  }
  *(short *)(param_1 + 0x3c) = *(short *)(param_1 + 0x3c) + 1;
  for (; iVar4 = local_14, iVar5 <= local_10; iVar5 = iVar5 + 1) {
    for (; iVar4 <= local_18; iVar4 = iVar4 + 1) {
      iVar7 = (*(int *)(param_1 + 0x28) * iVar5 + iVar4) * 0x10 + *(int *)(param_1 + 0x34);
      uVar6 = 0;
      if (*(short *)(iVar7 + 0xe) != 0) {
        do {
          sVar1 = *(short *)(param_1 + 0x3c);
          iVar3 = *(int *)((uint)uVar6 * 4 + *(int *)(iVar7 + 4));
          sVar2 = *(short *)(iVar3 + 0x16);
          *(short *)(iVar3 + 0x16) = sVar1;
          if ((sVar2 != sVar1) &&
             ((*(byte *)(*(int *)((uint)uVar6 * 4 + *(int *)(iVar7 + 4)) + 0x14) & 0x10) == 0)) {
            FUN_00439780();
          }
          uVar6 = uVar6 + 1;
        } while (uVar6 < *(ushort *)(iVar7 + 0xe));
      }
    }
  }
  return;
}

