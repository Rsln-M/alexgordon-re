// rea decompile_all
// name: FUN_0044ee90
// address: 0x44ee90
// body: available
// range: 0x44ee90-0x44ef71 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0044ee90(undefined4 param_1,byte param_2,undefined4 param_3)

{
  char cVar1;
  uint uVar2;
  int in_ECX;
  
  if ((param_2 & 4) == 0) {
    uVar2 = *(uint *)(in_ECX + 0x250);
    if (((((uVar2 == 7) || (uVar2 == 10)) || (uVar2 == 8)) || ((uVar2 == 9 || (uVar2 == 6)))) ||
       (uVar2 == 0xc)) {
      uVar2 = 1;
    }
    else {
      uVar2 = uVar2 & 0xffffff00;
    }
    cVar1 = FUN_0044ab10(param_1,uVar2);
    if (cVar1 != '\0') {
      FUN_0044eaf0();
      return 1;
    }
  }
  if ((param_2 & 2) == 0) {
    uVar2 = *(uint *)(in_ECX + 0x250);
    if (((uVar2 == 0xd) || (uVar2 == 0xe)) || (uVar2 == 0xf)) {
      uVar2 = 1;
    }
    else {
      uVar2 = uVar2 & 0xffffff00;
    }
    cVar1 = FUN_0044abc0(param_1,uVar2);
    if (cVar1 != '\0') {
      FUN_0044e970();
      return 1;
    }
  }
  if ((param_2 & 1) == 0) {
    cVar1 = FUN_0044ac70(param_1,*(int *)(in_ECX + 0x250) == 5,param_3);
    if (cVar1 != '\0') {
      FUN_0044e8b0();
      return 1;
    }
  }
  return 0;
}

