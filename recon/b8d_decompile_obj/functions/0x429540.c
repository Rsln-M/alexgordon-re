// rea decompile_all
// name: FUN_00429540
// address: 0x429540
// body: available
// range: 0x429540-0x42976c inclusive
// range: 0x429770-0x429892 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00429540(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  float fVar5;
  int in_ECX;
  uint uVar6;
  float10 fVar7;
  int local_24;
  int local_20;
  int local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  *(int *)(in_ECX + 0x1c8) = *(int *)(in_ECX + 0x1c8) + 10;
  iVar4 = *(int *)(in_ECX + 0x2c);
  local_18 = (uint)*(byte *)(iVar4 + 0x142);
  bVar1 = *(byte *)(iVar4 + 0x140);
  bVar2 = *(byte *)(iVar4 + 0x13f);
  local_14 = (uint)*(byte *)(iVar4 + 0x145);
  bVar3 = *(byte *)(iVar4 + 0x141);
  local_10 = (uint)*(byte *)(iVar4 + 0x144);
  local_c = (uint)*(byte *)(iVar4 + 0x143);
  if (*(int *)(in_ECX + 0x1e8) == 0) {
    fVar5 = 1.0;
  }
  else {
    fVar7 = (float10)FUN_005dedd0();
    fVar5 = (float)fVar7 * 0.5 + 0.5;
  }
  local_24 = (uint)bVar3 + (int)ROUND(fVar5 * (float)*(int *)(in_ECX + 0x1cc));
  local_20 = (uint)bVar1 + (int)ROUND((float)*(int *)(in_ECX + 0x1d0) * fVar5);
  local_1c = (uint)bVar2 + (int)ROUND((float)*(int *)(in_ECX + 0x1d4) * fVar5);
  local_18 = local_18 + (int)ROUND((float)*(int *)(in_ECX + 0x1d8) * fVar5);
  local_14 = local_14 + (int)ROUND((float)*(int *)(in_ECX + 0x1dc) * fVar5);
  local_10 = local_10 + (int)ROUND((float)*(int *)(in_ECX + 0x1e0) * fVar5);
  local_c = local_c + (int)ROUND((float)*(int *)(in_ECX + 0x1e4) * fVar5);
  fVar7 = (float10)FUN_005dedd0();
  bVar1 = *(byte *)(in_ECX + 0x1c4);
  uVar6 = 0;
  do {
    iVar4 = ((&local_24)[uVar6] * (0xff - (int)ROUND((float)bVar1 * ((float)fVar7 * 0.5 + 0.5)))) /
            0xff;
    (&local_24)[uVar6] = iVar4;
    if (iVar4 < 0) {
      (&local_24)[uVar6] = 0;
    }
    else if (0xff < iVar4) {
      (&local_24)[uVar6] = 0xff;
    }
    uVar6 = uVar6 + 1;
  } while (uVar6 < 7);
  *(undefined1 *)(in_ECX + 0x32) = (undefined1)local_1c;
  *(undefined1 *)(in_ECX + 0x34) = (undefined1)local_24;
  *(undefined1 *)(in_ECX + 0x33) = (undefined1)local_20;
  *(char *)(in_ECX + 0x35) = (char)(*(byte *)(*(int *)(in_ECX + 0x2c) + 0x13b) * local_18 >> 8);
  *(undefined1 *)(in_ECX + 0x44) = (undefined1)local_14;
  *(undefined1 *)(in_ECX + 0x43) = (undefined1)local_10;
  *(undefined1 *)(in_ECX + 0x42) = (undefined1)local_c;
  *(undefined1 *)(in_ECX + 0x36) = (undefined1)local_1c;
  *(undefined1 *)(in_ECX + 0x38) = (undefined1)local_24;
  *(undefined1 *)(in_ECX + 0x37) = (undefined1)local_20;
  *(char *)(in_ECX + 0x39) = (char)(*(byte *)(*(int *)(in_ECX + 0x2c) + 0x13c) * local_18 >> 8);
  *(undefined1 *)(in_ECX + 0x48) = (undefined1)local_14;
  *(undefined1 *)(in_ECX + 0x47) = (undefined1)local_10;
  *(undefined1 *)(in_ECX + 0x46) = (undefined1)local_c;
  *(undefined1 *)(in_ECX + 0x3a) = (undefined1)local_1c;
  *(undefined1 *)(in_ECX + 0x3c) = (undefined1)local_24;
  *(undefined1 *)(in_ECX + 0x3b) = (undefined1)local_20;
  *(char *)(in_ECX + 0x3d) = (char)(*(byte *)(*(int *)(in_ECX + 0x2c) + 0x13d) * local_18 >> 8);
  *(undefined1 *)(in_ECX + 0x4c) = (undefined1)local_14;
  *(undefined1 *)(in_ECX + 0x4b) = (undefined1)local_10;
  *(undefined1 *)(in_ECX + 0x3e) = (undefined1)local_1c;
  *(undefined1 *)(in_ECX + 0x40) = (undefined1)local_24;
  *(undefined1 *)(in_ECX + 0x3f) = (undefined1)local_20;
  *(undefined1 *)(in_ECX + 0x4a) = (undefined1)local_c;
  *(char *)(in_ECX + 0x41) = (char)(*(byte *)(*(int *)(in_ECX + 0x2c) + 0x13e) * local_18 >> 8);
  *(undefined1 *)(in_ECX + 0x50) = (undefined1)local_14;
  *(undefined1 *)(in_ECX + 0x4f) = (undefined1)local_10;
  *(undefined1 *)(in_ECX + 0x4e) = (undefined1)local_c;
  return;
}

