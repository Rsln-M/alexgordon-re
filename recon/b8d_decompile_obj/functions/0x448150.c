// rea decompile_all
// name: FUN_00448150
// address: 0x448150
// body: available
// range: 0x448150-0x4481a1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 * FUN_00448150(void)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_005c324a(0x3c);
  if (puVar1 == (undefined4 *)0x0) {
    return (undefined4 *)0x0;
  }
  puVar1[7] = 0xf;
  puVar1[6] = 0;
  *(undefined1 *)(puVar1 + 2) = 0;
  *puVar1 = cMinePreset::vftable;
  puVar1[9] = 0;
  *(undefined2 *)((int)puVar1 + 0x2a) = 0;
  *(undefined2 *)(puVar1 + 10) = 0;
  *(undefined2 *)((int)puVar1 + 0x2e) = 0;
  *(undefined2 *)(puVar1 + 0xb) = 0;
  *(undefined2 *)((int)puVar1 + 0x32) = 0;
  *(undefined2 *)(puVar1 + 0xc) = 0;
  *(undefined2 *)((int)puVar1 + 0x36) = 0;
  *(undefined2 *)(puVar1 + 0xd) = 0;
  *(undefined2 *)((int)puVar1 + 0x22) = 0;
  *(undefined2 *)(puVar1 + 8) = 0;
  return puVar1;
}

