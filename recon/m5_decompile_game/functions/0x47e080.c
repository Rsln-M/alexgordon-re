// rea decompile_all
// name: FUN_0047e080
// address: 0x47e080
// body: available
// range: 0x47e080-0x47e236 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e080(undefined4 param_1)

{
  char cVar1;
  int iVar2;
  int in_ECX;
  uint uVar3;
  uint uVar4;
  
  FUN_00489500(param_1);
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    DAT_0062f218 = DAT_0062f218 ^ 1;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    *(int *)(in_ECX + 0x104) = *(int *)(in_ECX + 0x104) + 100000;
    return;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    FUN_00412620(*(undefined4 *)(in_ECX + 0xfc));
    return;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    FUN_0047f240();
    return;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    FUN_0047f240();
    return;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    FUN_0047f240();
    return;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    FUN_0047f240();
    return;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    FUN_0047f240();
    return;
  }
  cVar1 = FUN_00489570();
  if (cVar1 != '\0') {
    iVar2 = FUN_0047e4f0();
    *(undefined4 *)(iVar2 + 0x24) = 5;
    iVar2 = FUN_0047e4f0();
    *(undefined4 *)(iVar2 + 0x34) = 10;
    uVar4 = 0x48;
    do {
      iVar2 = 7;
      uVar3 = uVar4;
      do {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        *(uint *)(uVar3 + DAT_0062f8c0) = *(uint *)(uVar3 + DAT_0062f8c0) | 7;
        uVar3 = uVar3 + 8;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      uVar4 = uVar4 + 0xa0;
    } while (uVar4 < 0x368);
    *(int *)(in_ECX + 0x104) = *(int *)(in_ECX + 0x104) + 1000000;
    *(int *)(in_ECX + 0x1488) = *(int *)(in_ECX + 0x1488) + 0x3c;
  }
  return;
}

