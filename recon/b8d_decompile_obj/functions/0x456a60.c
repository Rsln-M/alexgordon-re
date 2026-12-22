// rea decompile_all
// name: FUN_00456a60
// address: 0x456a60
// body: available
// range: 0x456a60-0x456b5c inclusive
// range: 0x456b60-0x456b8c inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00456a60(void)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  int in_ECX;
  undefined4 *puVar5;
  float10 extraout_ST0;
  
  iVar3 = FUN_0040e3f0("DATA\\FX\\bubble_body.jpg",0);
  iVar3 = *(int *)(iVar3 + 0x84);
  *(int *)(in_ECX + 0x7c) = iVar3;
  if (iVar3 != 0) {
    *(undefined4 *)(iVar3 + 0x2c) = 1;
  }
  if ((*(ushort *)(in_ECX + 0x30) & 8) != 0) {
    *(ushort *)(in_ECX + 0x7a) = *(ushort *)(in_ECX + 0x7a) | 0x1f;
    *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) | 3;
    uVar4 = FUN_0040b850();
    *(float *)(in_ECX + 0x1c) = (float)extraout_ST0;
    *(float *)(in_ECX + 0x1c8) = (float)extraout_ST0;
    *(undefined4 *)(in_ECX + 0x28) = uVar4;
    *(float *)(in_ECX + 0x20) = (float)extraout_ST0;
    *(float *)(in_ECX + 0x1cc) = (float)extraout_ST0;
    *(float *)(in_ECX + 0x14) = (float)extraout_ST0;
    *(float *)(in_ECX + 0x1c0) = (float)extraout_ST0;
    *(float *)(in_ECX + 0x18) = (float)extraout_ST0;
    *(float *)(in_ECX + 0x1c4) = (float)extraout_ST0;
  }
  FUN_00408030();
  *(undefined4 *)(in_ECX + 0x1d8) = *(undefined4 *)(in_ECX + 0xc);
  *(undefined4 *)(in_ECX + 0x1dc) = *(undefined4 *)(in_ECX + 0x10);
  *(undefined4 *)(in_ECX + 0x1e4) = 200;
  *(undefined4 *)(in_ECX + 700) = 0;
  *(undefined4 *)(in_ECX + 0x2c0) = 0;
  *(undefined4 *)(in_ECX + 0x2c4) = 0;
  iVar3 = FUN_0040e3f0("DATA\\FX\\bubble_dust.tga",0);
  *(undefined4 *)(in_ECX + 0x2b4) = *(undefined4 *)(iVar3 + 0x84);
  iVar3 = FUN_0040e3f0("DATA\\FX\\bubble_glow.tga",0);
  *(undefined4 *)(in_ECX + 0x2b8) = *(undefined4 *)(iVar3 + 0x84);
  puVar5 = (undefined4 *)(in_ECX + 0x204);
  iVar3 = 5;
  do {
    iVar1 = *(int *)(in_ECX + 0x28);
    uVar2 = *(undefined4 *)(in_ECX + 0x2b4);
    puVar5[1] = *(undefined4 *)(iVar1 + 0x1c0);
    uVar4 = *(undefined4 *)(iVar1 + 0x1c4);
    *puVar5 = uVar2;
    puVar5[2] = uVar4;
    puVar5 = puVar5 + 10;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}

