// rea decompile_all
// name: FUN_0047b590
// address: 0x47b590
// body: available
// range: 0x47b590-0x47b897 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047b590(void)

{
  int iVar1;
  int in_EAX;
  
  if (*(char *)(in_EAX + 0x1629) == '\0') {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    *(int *)(DAT_0062f8c0 + 0x30) = *(int *)(DAT_0062f8c0 + 0x30) + 1;
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    iVar1 = DAT_0062f8c0;
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if (*(int *)(iVar1 + 0x2c) == *(int *)(DAT_0062f8c0 + 0x28)) {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar1 = DAT_0062f8c0;
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      if (*(uint *)(iVar1 + 0x3c) < *(uint *)(DAT_0062f8c0 + 0x30)) {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        iVar1 = DAT_0062f8c0;
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        *(undefined4 *)(DAT_0062f8c0 + 0x3c) = *(undefined4 *)(iVar1 + 0x30);
      }
    }
  }
  else {
    if (*(char *)(in_EAX + 0x1628) == '\0') {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(int *)(DAT_0062f8c0 + 0x28) = *(int *)(DAT_0062f8c0 + 0x28) + 1;
    }
    else {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(undefined4 *)(DAT_0062f8c0 + 0x28) = 0;
    }
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    *(undefined4 *)(DAT_0062f8c0 + 0x30) = 0;
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    iVar1 = DAT_0062f8c0;
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if (*(uint *)(iVar1 + 0x2c) < *(uint *)(DAT_0062f8c0 + 0x28)) {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar1 = DAT_0062f8c0;
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(undefined4 *)(DAT_0062f8c0 + 0x2c) = *(undefined4 *)(iVar1 + 0x28);
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar1 = DAT_0062f8c0;
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(undefined4 *)(DAT_0062f8c0 + 0x3c) = *(undefined4 *)(iVar1 + 0x30);
      return;
    }
  }
  return;
}

