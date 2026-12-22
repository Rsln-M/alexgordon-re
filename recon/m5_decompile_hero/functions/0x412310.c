// rea decompile_all
// name: FUN_00412310
// address: 0x412310
// body: available
// range: 0x412310-0x4125ad inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00412310(void)

{
  byte bVar1;
  int *piVar2;
  int in_ECX;
  
  *(undefined2 *)(in_ECX + 0x218) = 0xffff;
  *(undefined2 *)(in_ECX + 0x21a) = 0xb72;
  FUN_004110a0();
  *(undefined2 *)(in_ECX + 0x10a0) = 0;
  *(undefined2 *)(in_ECX + 0x10a2) = 0;
  *(undefined4 *)(in_ECX + 0x20c) = 0x3f800000;
  *(undefined4 *)(in_ECX + 0x208) = 0x3f800000;
  FUN_004015e0(in_ECX + 0x1c0,in_ECX + 0x1c8,*(undefined1 *)(in_ECX + 0x214));
  FUN_00410140(0x3f800000);
  *(undefined4 *)(in_ECX + 0x1d4) = 0;
  *(undefined1 *)(in_ECX + 0x538) = 0;
  *(undefined4 *)(in_ECX + 0x1d0) = 0;
  *(undefined4 *)(in_ECX + 0x530) = 0;
  *(undefined4 *)(in_ECX + 0x544) = 0;
  *(undefined1 *)(in_ECX + 0x548) = 0;
  *(undefined1 *)(in_ECX + 0x549) = 0;
  *(undefined1 *)(in_ECX + 0x54c) = 0;
  *(undefined1 *)(in_ECX + 0x54a) = 0;
  *(undefined1 *)(in_ECX + 0x54b) = 0;
  *(undefined4 *)(in_ECX + 0x574) = 0;
  *(undefined1 *)(in_ECX + 0x54e) = 0;
  *(undefined1 *)(in_ECX + 0x54f) = 0;
  *(undefined1 *)(in_ECX + 0x550) = 0;
  *(undefined4 *)(in_ECX + 0x53c) = *(undefined4 *)(in_ECX + 0x1d0);
  *(undefined4 *)(in_ECX + 0x540) = *(undefined4 *)(in_ECX + 0x1d4);
  *(undefined1 *)(in_ECX + 0x552) = 0;
  *(undefined4 *)(in_ECX + 0xef8) = 0;
  *(undefined1 *)(in_ECX + 0x553) = 0;
  *(undefined4 *)(in_ECX + 0xf08) = 0;
  *(undefined1 *)(in_ECX + 0x554) = 0;
  *(undefined4 *)(in_ECX + 0xf0c) = 0;
  *(undefined1 *)(in_ECX + 0x556) = 0;
  *(undefined4 *)(in_ECX + 0xf10) = 0;
  *(undefined4 *)(in_ECX + 0x558) = 0;
  *(undefined4 *)(in_ECX + 0xf14) = 0;
  *(undefined4 *)(in_ECX + 0x55c) = 0;
  *(undefined4 *)(in_ECX + 0xf18) = 0;
  *(undefined1 *)(in_ECX + 0x555) = 0;
  *(undefined4 *)(in_ECX + 0xf1c) = 0;
  *(undefined4 *)(in_ECX + 0xec8) = 0;
  *(undefined4 *)(in_ECX + 0xf20) = 0;
  *(undefined4 *)(in_ECX + 0xecc) = 2000;
  *(undefined4 *)(in_ECX + 0xed0) = 0;
  *(undefined1 *)(in_ECX + 0xed4) = 0;
  *(undefined4 *)(in_ECX + 0xed8) = 0;
  *(undefined4 *)(in_ECX + 0xedc) = 0;
  *(undefined1 *)(in_ECX + 0x560) = 0;
  *(undefined4 *)(in_ECX + 0xee8) = 0;
  *(undefined4 *)(in_ECX + 0xeec) = 0;
  *(undefined1 *)(in_ECX + 0x54d) = 0;
  *(undefined1 *)(in_ECX + 0xef0) = 0;
  *(undefined4 *)(in_ECX + 0xef4) = 0;
  *(undefined4 *)(in_ECX + 0xefc) = 0;
  *(undefined4 *)(in_ECX + 0xf00) = 0;
  *(undefined1 *)(in_ECX + 0xf04) = 0;
  *(undefined4 *)(in_ECX + 0xf24) = 0;
  bVar1 = *(byte *)(*(int *)(in_ECX + 0x70) + 0x178);
  if (((bVar1 & 2) == 0) || (((bVar1 & 1) != 0 && (*(float *)(in_ECX + 0x1dc) <= 0.0)))) {
    FUN_0040e840(in_ECX,1,1);
  }
  else {
    FUN_0040e840(in_ECX,1,1);
    *(undefined1 *)(in_ECX + 0x552) = 1;
    *(undefined1 *)(in_ECX + 0x1070) = 0;
    *(undefined4 *)(in_ECX + 0xec0) = 0;
    piVar2 = *(int **)(*(int *)(in_ECX + 0x70) + 0x170);
    (**(code **)(*piVar2 + 0x10))(piVar2[0x1e],0);
    *(undefined1 *)(in_ECX + 0x1070) = 1;
    *(undefined1 *)(in_ECX + 0x550) = 1;
    *(undefined1 *)(in_ECX + 0x54f) = 1;
  }
  *(undefined1 *)(in_ECX + 0x551) = 0;
  *(undefined4 *)(in_ECX + 0xf2c) = 0;
  *(undefined4 *)(in_ECX + 0xec0) = 0;
  *(undefined4 *)(in_ECX + 0x1088) = 0;
  *(undefined1 *)(in_ECX + 0x1070) = 0;
  *(undefined4 *)(in_ECX + 0x1084) = 0;
  *(undefined4 *)(in_ECX + 0xee0) = 1;
  *(undefined4 *)(in_ECX + 0xee4) = 0;
  *(undefined4 *)(in_ECX + 0x1090) = 0;
  *(undefined4 *)(in_ECX + 0x1094) = 0;
  *(undefined4 *)(in_ECX + 0x1098) = 0;
  *(undefined4 *)(in_ECX + 0x109c) = 0;
  FUN_004125b0();
  *(undefined4 *)(in_ECX + 0xc) = *(undefined4 *)(in_ECX + 0x1d8);
  *(undefined4 *)(in_ECX + 0x10) = *(undefined4 *)(in_ECX + 0x1dc);
  FUN_0041f5f0();
  return;
}

