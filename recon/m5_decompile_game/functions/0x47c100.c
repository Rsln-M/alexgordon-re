// rea decompile_all
// name: FUN_0047c100
// address: 0x47c100
// body: available
// range: 0x47c100-0x47c1b1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047c100(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  int in_ECX;
  
  *(undefined4 *)(in_ECX + 0x14d8) = param_1;
  *(undefined4 *)(in_ECX + 0x14dc) = param_2;
  switch(param_3) {
  case 1:
  case 2:
    iVar2 = *(int *)(in_ECX + 0xfc);
    uVar3 = *(undefined4 *)(in_ECX + 0xa4);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x260) = 1;
      *(undefined4 *)(iVar2 + 0x25c) = uVar3;
    }
    break;
  case 0xfffffffe:
  case 0xffffffff:
    iVar2 = *(int *)(in_ECX + 0xfc);
    uVar3 = *(undefined4 *)(in_ECX + 0xa4);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x270) = 1;
      *(undefined4 *)(iVar2 + 0x26c) = uVar3;
    }
  }
  if (*(int *)(in_ECX + 0xfc) != 0) {
    FUN_0041c160();
  }
  cVar1 = *(char *)(in_ECX + 0x14e0);
  *(undefined1 *)(in_ECX + 0x14e0) = 1;
  if (cVar1 != '\x01') {
    *(undefined1 *)(in_ECX + 0x14e1) = 1;
  }
  return;
}

