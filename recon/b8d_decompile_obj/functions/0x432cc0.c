// rea decompile_all
// name: FUN_00432cc0
// address: 0x432cc0
// body: available
// range: 0x432cc0-0x432d48 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432cc0(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 *in_EAX;
  undefined4 *in_ECX;
  undefined4 in_EDX;
  
  *(undefined4 *)(in_EAX + 0x34) = in_EDX;
  *(undefined4 *)(in_EAX + 2) = param_2;
  *in_EAX = param_1;
  *(undefined4 *)(in_EAX + 0x10) = 0x3f800000;
  *(undefined4 *)(in_EAX + 0x12) = 0;
  *(undefined4 *)(in_EAX + 0x14) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x16) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x18) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x1a) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x20) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x22) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x24) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x26) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x1c) = 0x3f800000;
  *(undefined4 *)(in_EAX + 0x1e) = 0;
  *(undefined4 *)(in_EAX + 0x28) = 0x3f800000;
  *(undefined4 *)(in_EAX + 0x2a) = 0;
  *(undefined4 *)(in_EAX + 0x2c) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x2e) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x30) = 0x437f0000;
  *(undefined4 *)(in_EAX + 0x32) = 0x437f0000;
  *(undefined4 *)(in_EAX + 8) = param_3;
  *(undefined4 *)(in_EAX + 4) = *in_ECX;
  *(undefined4 *)(in_EAX + 6) = in_ECX[1];
  *(undefined4 *)(in_EAX + 10) = param_4;
  *(undefined4 *)(in_EAX + 0x38) = 0;
  *(undefined4 *)(in_EAX + 0x36) = 0;
  *(undefined4 *)(in_EAX + 0x3a) = 0;
  *(undefined4 *)(in_EAX + 0xe) = 0;
  *(undefined4 *)(in_EAX + 0xc) = 0;
  return;
}

