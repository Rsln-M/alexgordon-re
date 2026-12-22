// rea decompile_all
// name: FUN_00414540
// address: 0x414540
// body: available
// range: 0x414540-0x4146bf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00414540(int param_1,undefined4 *param_2,undefined4 *param_3)

{
  int iVar1;
  int in_ECX;
  
  if ((*(int *)(param_1 + 0x10) != 0) && ((*(byte *)(*(int *)(param_1 + 0x10) + 0x14) & 8) != 0)) {
    FUN_0041ef80();
  }
  if (*(float *)(param_1 + 4) < -0.2) {
    *(undefined4 *)(in_ECX + 0x530) = 0;
  }
  iVar1 = *(int *)(param_1 + 0xc);
  if ((iVar1 != 0) && (*(short *)(*(int *)(iVar1 + 0x2c) + 4) == 0x456)) {
    if (0 < *(int *)(in_ECX + 0xed8)) {
      return;
    }
    if (*(int *)(in_ECX + 0xf24) != 0) {
      return;
    }
    if (*(float *)(param_1 + 8) < 0.0) {
      *(int *)(in_ECX + 0xf24) = iVar1;
      *(undefined4 *)(in_ECX + 0xf20) = 0xbf800000;
      return;
    }
  }
  *(undefined4 *)(in_ECX + 0xc) = *param_2;
  *(undefined4 *)(in_ECX + 0x10) = param_2[1];
  *(undefined4 *)(in_ECX + 0x1d0) = *param_3;
  *(undefined4 *)(in_ECX + 0x1d4) = param_3[1];
  if (*(int *)(param_1 + 0xc) == 0) {
    if ((*(byte *)(*(int *)(param_1 + 0x10) + 0x14) & 2) != 0) {
      *(undefined1 *)(in_ECX + 0x54e) = 1;
    }
    if ((*(byte *)(*(int *)(param_1 + 0x10) + 0x14) & 4) != 0) {
      *(undefined1 *)(in_ECX + 0x555) = 1;
    }
    iVar1 = *(int *)(in_ECX + 0xef4);
    if (((iVar1 != 0) && (*(short *)(*(int *)(iVar1 + 0x2c) + 4) == 0x455)) &&
       ((*(ushort *)(iVar1 + 0x1f0) & 1) == 0)) {
      if (((*(ushort *)(iVar1 + 0x1f0) & 2) != 0) && (0.009424779 < ABS(*(float *)(in_ECX + 0xf0c)))
         ) {
        FUN_004086f0("HERO_LAND",0x3f800000);
      }
      *(float *)(in_ECX + 0xf0c) = -*(float *)(in_ECX + 0xf0c) * 0.5;
    }
  }
  else if ((*(short *)(*(int *)(*(int *)(param_1 + 0xc) + 0x2c) + 4) == 0x44d) &&
          (*(undefined1 *)(in_ECX + 0x54a) = 1, 300.0 < *(float *)(*(int *)(param_1 + 0xc) + 0x1c)))
  {
    *(undefined1 *)(in_ECX + 0x54b) = 1;
    return;
  }
  return;
}

