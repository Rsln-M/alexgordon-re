// rea decompile_all
// name: FUN_0041d250
// address: 0x41d250
// body: available
// range: 0x41d250-0x41d3bf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0041d250(float param_1,int param_2,float *param_3)

{
  int *piVar1;
  char cVar2;
  int in_ECX;
  
  if ((((param_1 < 0.0) && (0 < *(int *)(in_ECX + 0xed8))) || (*(int *)(in_ECX + 0xee8) != 0)) ||
     ((*(int *)(in_ECX + 0xeec) != 0 ||
      (((param_2 != 0 && (*(short *)(*(int *)(param_2 + 0x2c) + 4) == 0xce)) &&
       ((*(char *)(param_2 + 0x4e8) == '\x01' &&
        (cVar2 = (**(code **)(**(int **)(*(int *)(in_ECX + 0x70) + 0x170) + 0x14))(), cVar2 != '\0')
        ))))))) {
    return 0;
  }
  if (*(int *)(in_ECX + 0xee8) == 0) {
    *(float *)(in_ECX + 0x1d0) = *(float *)(in_ECX + 0x1d0) + *param_3;
    *(float *)(in_ECX + 0x1d4) = param_3[1] + *(float *)(in_ECX + 0x1d4);
    if (param_1 < 0.0) {
      FUN_004086f0("HERO_DAMAGE",0x3f800000);
      if (DAT_0062f218 != '\0') {
        param_1 = 0.0;
      }
      FUN_00410dd0(param_1);
      *(undefined4 *)(in_ECX + 0xed8) = 100;
      *(undefined4 *)(in_ECX + 0xedc) = 5;
      *(undefined1 *)(in_ECX + 0xed4) = 1;
      if (*(float *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x6c) <= 0.0) {
        *(undefined4 *)(in_ECX + 0xee8) = 1;
        FUN_00410000(0x3f800000);
        FUN_00410140(0x3f800000);
        return 1;
      }
    }
  }
  else {
    piVar1 = *(int **)(*(int *)(in_ECX + 0x70) + 0x170);
    (**(code **)(*piVar1 + 0xc))(param_1 + (float)piVar1[0x1b],0);
  }
  return 1;
}

