// rea decompile_all
// name: FUN_00478350
// address: 0x478350
// body: available
// range: 0x478350-0x4783ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00478350(void)

{
  int iVar1;
  undefined4 uVar2;
  int in_ECX;
  
  FUN_00408030();
  *(undefined4 *)(in_ECX + 0x1d8) = *(undefined4 *)(in_ECX + 0xc);
  *(undefined4 *)(in_ECX + 0x1dc) = *(undefined4 *)(in_ECX + 0x10);
  *(undefined4 *)(in_ECX + 0x32) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x36) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x3a) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x3e) = 0xffffffff;
  *(undefined4 *)(in_ECX + 0x42) = 0;
  *(undefined4 *)(in_ECX + 0x46) = 0;
  *(undefined4 *)(in_ECX + 0x4a) = 0;
  *(undefined4 *)(in_ECX + 0x4e) = 0;
  uVar2 = FUN_00478960();
  *(undefined4 *)(in_ECX + 0x2c0) = uVar2;
  FUN_0040e940(in_ECX);
  FUN_0040e840(in_ECX,1,1);
  iVar1 = *(int *)(in_ECX + 0x2c0);
  FUN_00403990(iVar1 + 0x138,0,0xffffffff);
  *(undefined4 *)(in_ECX + 0x2b4) = *(undefined4 *)(iVar1 + 0x154);
  *(undefined4 *)(in_ECX + 0x2b8) = *(undefined4 *)(iVar1 + 0x158);
  *(undefined4 *)(in_ECX + 700) = *(undefined4 *)(iVar1 + 0x15c);
  return;
}

