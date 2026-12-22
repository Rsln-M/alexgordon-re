// rea decompile_all
// name: FUN_004282e0
// address: 0x4282e0
// body: available
// range: 0x4282e0-0x4283a5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004282e0(int param_1,char *param_2)

{
  char cVar1;
  undefined4 *puVar2;
  uint uVar3;
  char *pcVar4;
  int iVar5;
  undefined4 *puVar6;
  
  puVar6 = (undefined4 *)**(undefined4 **)(param_1 + 4);
  while( true ) {
    puVar2 = *(undefined4 **)(param_1 + 4);
    if (param_1 == 0) {
      FUN_005c393c();
    }
    if (puVar6 == puVar2) {
      return 0;
    }
    if (param_1 == 0) {
      FUN_005c393c();
    }
    if (puVar6 == *(undefined4 **)(param_1 + 4)) {
      FUN_005c393c();
    }
    pcVar4 = param_2;
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    uVar3 = *(uint *)(puVar6[2] + 0x18);
    iVar5 = FUN_004283b0();
    if (((iVar5 == 0) && ((uint)((int)pcVar4 - (int)(param_2 + 1)) <= uVar3)) &&
       (uVar3 == (int)pcVar4 - (int)(param_2 + 1))) break;
    if (puVar6 == *(undefined4 **)(param_1 + 4)) {
      FUN_005c393c();
    }
    puVar6 = (undefined4 *)*puVar6;
  }
  if (puVar6 == *(undefined4 **)(param_1 + 4)) {
    FUN_005c393c();
  }
  return puVar6[2];
}

