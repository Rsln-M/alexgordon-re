// rea decompile_all
// name: FUN_00432100
// address: 0x432100
// body: available
// range: 0x432100-0x432275 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432100(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  undefined4 in_EAX;
  undefined4 *in_ECX;
  undefined4 *in_EDX;
  int unaff_ESI;
  
  *(undefined4 *)(unaff_ESI + 0x28) = in_EAX;
  *(undefined4 *)(unaff_ESI + 0x40) = param_1;
  *(undefined1 *)(unaff_ESI + 0x38) = 1;
  *(undefined4 *)(unaff_ESI + 0x44) = *in_EDX;
  *(undefined4 *)(unaff_ESI + 0x48) = in_EDX[1];
  *(undefined4 *)(unaff_ESI + 0x4c) = in_EDX[2];
  *(undefined4 *)(unaff_ESI + 0x50) = in_EDX[3];
  *(undefined4 *)(unaff_ESI + 0x54) = in_EDX[4];
  *(undefined4 *)(unaff_ESI + 0x58) = in_EDX[5];
  *(undefined4 *)(unaff_ESI + 0x5c) = in_EDX[6];
  *(undefined4 *)(unaff_ESI + 0x60) = in_EDX[7];
  *(undefined4 *)(unaff_ESI + 100) = in_EDX[8];
  *(undefined4 *)(unaff_ESI + 0x68) = in_EDX[9];
  *(undefined4 *)(unaff_ESI + 0x6c) = in_EDX[10];
  *(undefined4 *)(unaff_ESI + 0x70) = *in_ECX;
  *(undefined4 *)(unaff_ESI + 0x74) = in_ECX[1];
  *(undefined4 *)(unaff_ESI + 0x78) = in_ECX[2];
  *(undefined4 *)(unaff_ESI + 0x7c) = in_ECX[3];
  *(undefined4 *)(unaff_ESI + 0x80) = in_ECX[4];
  *(undefined4 *)(unaff_ESI + 0x84) = in_ECX[5];
  *(undefined4 *)(unaff_ESI + 0x88) = in_ECX[6];
  *(undefined4 *)(unaff_ESI + 0x8c) = in_ECX[7];
  *(undefined4 *)(unaff_ESI + 0x90) = in_ECX[8];
  *(undefined4 *)(unaff_ESI + 0x94) = in_ECX[9];
  *(undefined4 *)(unaff_ESI + 0x98) = in_ECX[10];
  *(undefined4 *)(unaff_ESI + 0x9c) = param_3;
  *(undefined4 *)(unaff_ESI + 0xa0) = param_4;
  *(undefined4 *)(unaff_ESI + 0x3c) = param_5;
  *(undefined4 *)(unaff_ESI + 0xbc) = 0;
  *(undefined4 *)(unaff_ESI + 0x24) = 0;
  *(undefined4 *)(unaff_ESI + 0xa4) = 1;
  *(undefined4 *)(unaff_ESI + 0xa8) = param_2;
  *(undefined4 *)(unaff_ESI + 0xc) = 0;
  *(undefined4 *)(unaff_ESI + 0x10) = 0;
  FUN_00432c70();
  *(undefined4 *)(unaff_ESI + 0xc4) = 0;
  *(undefined4 *)(unaff_ESI + 200) = 0;
  *(undefined4 *)(unaff_ESI + 0x2c) = 0;
  *(undefined4 *)(unaff_ESI + 0xcc) = 0x3f800000;
  *(undefined4 *)(unaff_ESI + 0xd0) = 0;
  *(undefined4 *)(unaff_ESI + 0xd4) = 0;
  *(undefined4 *)(unaff_ESI + 0x20) = 0x3f800000;
  *(undefined4 *)(unaff_ESI + 0x1c) = 0x3f800000;
  *(undefined4 *)(unaff_ESI + 0x18) = 0x3f800000;
  *(undefined4 *)(unaff_ESI + 0xe0) = 0;
  *(undefined4 *)(unaff_ESI + 0xdc) = 0;
  *(undefined4 *)(unaff_ESI + 0xe4) = 0;
  *(undefined4 *)(unaff_ESI + 0xd8) = 0;
  *(undefined4 *)(unaff_ESI + 0xe8) = 0;
  *(undefined4 *)(unaff_ESI + 0xf8) = 0;
  *(undefined4 *)(unaff_ESI + 0xec) = 0;
  *(undefined4 *)(unaff_ESI + 0xf4) = 0;
  *(undefined4 *)(unaff_ESI + 0xf0) = 0;
  *(undefined4 *)(unaff_ESI + 0xfc) = 0;
  *(undefined4 *)(unaff_ESI + 0x100) = 0x40c90fdb;
  *(undefined4 *)(unaff_ESI + 0x104) = 0;
  return;
}

