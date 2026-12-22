// rea decompile_all
// name: FUN_0042bcb0
// address: 0x42bcb0
// body: available
// range: 0x42bcb0-0x42be47 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042bcb0(ushort *param_1)

{
  ushort uVar1;
  int in_EAX;
  int iVar2;
  float10 fVar3;
  float local_18;
  float local_14;
  float local_10 [3];
  
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  *(undefined1 *)(param_1 + 0x20) = 0;
  FUN_0042ca00();
  *(undefined4 *)(param_1 + 0xe) = *(undefined4 *)(in_EAX + 0x1c);
  *(undefined4 *)(param_1 + 0x10) = *(undefined4 *)(in_EAX + 0x20);
  *(undefined4 *)(param_1 + 0x12) = *(undefined4 *)(in_EAX + 0x24);
  *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(in_EAX + 0x28);
  *(undefined4 *)(param_1 + 0x16) = *(undefined4 *)(in_EAX + 0x2c);
  *(undefined4 *)(param_1 + 0x18) = *(undefined4 *)(in_EAX + 0x30);
  *(undefined4 *)(param_1 + 0x1a) = *(undefined4 *)(in_EAX + 0x34);
  *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(in_EAX + 0x38);
  *(undefined4 *)(param_1 + 0x1e) = *(undefined4 *)(in_EAX + 0x3c);
  local_10[0] = *(float *)(param_1 + 0x34);
  param_1[0x2c] = 0;
  param_1[0x2d] = 0;
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  *(ushort **)(param_1 + 0x22) = param_1;
  local_10[0] = local_10[0] * (float)param_1[1];
  *(uint *)(param_1 + 0x26) = (uint)*param_1 << 10;
  local_18 = (float)(int)ROUND(local_10[0]);
  if ((int)local_18 < 1) {
    param_1[0x28] = 0;
    param_1[0x29] = 0;
  }
  else {
    *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x26) / (int)local_18;
  }
  iVar2 = *(int *)(param_1 + 0x22);
  uVar1 = param_1[0x1a];
  if (iVar2 != 0) {
    *(undefined1 *)(param_1 + 0x2a) = 4;
    param_1[0x2c] = 0;
    param_1[0x2d] = 0;
    param_1[0x2e] = 0;
    param_1[0x2f] = 0;
    if (*(char *)(iVar2 + 0x18) == '\0') {
      iVar2 = (int)(short)uVar1 << 10;
    }
    else {
      *(undefined1 *)(param_1 + 0x2a) = 6;
      iVar2 = *(int *)(param_1 + 0x26) + (short)uVar1 * -0x400 + -1;
    }
    *(byte *)(param_1 + 0x2a) = (byte)param_1[0x2a] | 1;
    *(int *)(param_1 + 0x24) = iVar2;
  }
  FUN_004015e0(&local_18,local_10,1);
  iVar2 = *(int *)(param_1 + 0x1e) * 0x1c;
  *(undefined4 *)(param_1 + 0x40) = *(undefined4 *)(&DAT_00628ab4 + *(int *)(param_1 + 0x1e) * 0x1c)
  ;
  if ((*(float *)(&DAT_00628ac0 + iVar2) == 0.0) && (*(float *)(&DAT_00628ac4 + iVar2) == 0.0)) {
    local_18 = *(float *)(param_1 + 0x12);
    local_14 = *(float *)(param_1 + 0x14);
  }
  else {
    local_18 = *(float *)(&DAT_00628ac0 + iVar2);
    local_14 = *(float *)(&DAT_00628ac4 + iVar2);
  }
  local_18 = local_18 - *(float *)(param_1 + 0xe);
  local_10[0] = local_14 - *(float *)(param_1 + 0x10);
  fVar3 = (float10)FUN_005deb8a();
  local_10[0] = (float)fVar3;
  fVar3 = (float10)FUN_005deb4a();
  *(float *)(param_1 + 0x3e) = (float)fVar3;
  return;
}

