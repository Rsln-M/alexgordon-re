// rea decompile_all
// name: FUN_00449310
// address: 0x449310
// body: available
// range: 0x449310-0x44956f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00449310(int param_1)

{
  ushort *puVar1;
  float fVar2;
  byte bVar3;
  ushort uVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  float local_8;
  float local_4;
  
  iVar5 = FUN_0040b040();
  *(int *)(param_1 + 0x2c8) = iVar5;
  *(undefined4 *)(iVar5 + 0x278) = 0;
  *(undefined4 *)(*(int *)(param_1 + 0x2c8) + 0x28) = *(undefined4 *)(param_1 + 0x28);
  uVar4 = 0x20;
  if (*(char *)(param_1 + 0x298) != '\0') {
    uVar4 = 0x24;
  }
  if (*(char *)(param_1 + 0x299) == '\0') {
    uVar4 = uVar4 | 2;
  }
  else {
    uVar4 = uVar4 | 1;
  }
  if (*(char *)(param_1 + 0x29b) != '\0') {
    uVar4 = uVar4 | 0x200;
  }
  iVar5 = *(int *)(param_1 + 0x2c8);
  *(ushort *)(iVar5 + 0x274) = uVar4 | 0x80;
  if ((uVar4 & 0x30) == 0) {
    *(undefined2 *)(iVar5 + 0x218) = 0x66;
    *(undefined2 *)(iVar5 + 0x21a) = 0x62;
  }
  else {
    *(undefined2 *)(iVar5 + 0x218) = 4;
    *(undefined2 *)(iVar5 + 0x21a) = 0;
  }
  bVar3 = *(byte *)(*(int *)(param_1 + 0x2c) + 0x139);
  iVar5 = *(int *)(param_1 + 0x2c8);
  pcVar6 = (char *)(*(int *)(param_1 + 0x2c) + 0x38);
  if (*pcVar6 != '\0') {
    iVar7 = FUN_0040e3f0(pcVar6,0);
    iVar7 = *(int *)(iVar7 + 0x84);
    *(int *)(iVar5 + 0x7c) = iVar7;
    if ((bVar3 != 0) && (iVar7 != 0)) {
      *(uint *)(iVar7 + 0x2c) = (uint)bVar3;
    }
  }
  *(undefined2 *)(*(int *)(param_1 + 0x2c8) + 0x1e2) = 0;
  *(float *)(*(int *)(param_1 + 0x2c8) + 0x290) = (float)(int)*(short *)(param_1 + 0x2b8) / 100.0;
  iVar5 = *(int *)(param_1 + 0x2c8);
  *(undefined4 *)(iVar5 + 0x22c) = 0;
  *(undefined4 *)(iVar5 + 0x230) = 0;
  iVar5 = *(int *)(param_1 + 0x2c8);
  *(undefined4 *)(iVar5 + 0x294) = *(undefined4 *)(param_1 + 0x1c8);
  *(undefined4 *)(iVar5 + 0x298) = *(undefined4 *)(param_1 + 0x1cc);
  *(int *)(*(int *)(param_1 + 0x2c8) + 0x2a4) = param_1;
  iVar5 = *(int *)(param_1 + 0x2c8);
  *(undefined4 *)(iVar5 + 0x1d0) = 0;
  *(undefined4 *)(iVar5 + 0x1d4) = 0;
  local_8 = *(float *)(param_1 + 0x1c0) + *(float *)(param_1 + 0xc) +
            *(float *)(param_1 + 0x1c8) * 0.5;
  local_4 = *(float *)(param_1 + 0x1c4) + *(float *)(param_1 + 0x10) +
            *(float *)(param_1 + 0x1cc) * 0.5;
  (**(code **)(**(int **)(param_1 + 0x2c8) + 0x78))(&local_8);
  if (((*(byte *)(*(int *)(param_1 + 0x2c) + 6) & 0x80) != 0) &&
     (iVar5 = *(int *)(param_1 + 0x2c8), (*(byte *)(*(int *)(iVar5 + 0x2c) + 6) & 0x80) == 0)) {
    *(byte *)(iVar5 + 0x1fc) = *(byte *)(iVar5 + 0x1fc) | 8;
    puVar1 = (ushort *)(*(int *)(iVar5 + 0x2c) + 6);
    *puVar1 = *puVar1 | 0x80;
    FUN_004015e0(iVar5 + 0x1c0,iVar5 + 0x1c8,*(undefined1 *)(iVar5 + 0x214));
  }
  if (*(char *)(param_1 + 0x284) == '\x04') {
    fVar2 = *(float *)(param_1 + 0x1cc);
    iVar5 = *(int *)(param_1 + 0x2c8);
    *(undefined4 *)(iVar5 + 0x29c) = 0;
    *(float *)(iVar5 + 0x2a0) = fVar2 * 0.5;
  }
  local_8 = 0.0;
  if (*(int *)(param_1 + 0x2a0) < 1) {
    local_8 = 1.0;
  }
  FUN_0043e3b0();
  return;
}

