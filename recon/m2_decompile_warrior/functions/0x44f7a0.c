// rea decompile_all
// name: FUN_0044f7a0
// address: 0x44f7a0
// body: available
// range: 0x44f7a0-0x44f7ec inclusive
// range: 0x44f7f0-0x44f867 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044f7a0(void)

{
  undefined4 *in_EAX;
  undefined4 *puVar1;
  int iVar2;
  
  in_EAX[7] = 0xf;
  in_EAX[6] = 0;
  *(undefined1 *)(in_EAX + 2) = 0;
  in_EAX[8] = 0x3f800000;
  in_EAX[9] = 0x40400000;
  in_EAX[10] = 0xfa;
  in_EAX[0xd] = 0;
  in_EAX[0xb] = 0x41000000;
  in_EAX[0xe] = 0;
  in_EAX[0xc] = 0x41000000;
  in_EAX[0x10] = 0;
  in_EAX[0xf] = 0;
  *in_EAX = cWarriorPreset::vftable;
  puVar1 = in_EAX + 0x11;
  iVar2 = 0x11;
  do {
    puVar1[1] = 0;
    *(undefined2 *)((int)puVar1 + 10) = 0;
    *(undefined2 *)(puVar1 + 2) = 0;
    *(undefined2 *)((int)puVar1 + 0xe) = 0;
    *(undefined2 *)(puVar1 + 3) = 0;
    *(undefined2 *)((int)puVar1 + 0x12) = 0;
    *(undefined2 *)(puVar1 + 4) = 0;
    *(undefined2 *)((int)puVar1 + 0x16) = 0;
    *(undefined2 *)(puVar1 + 5) = 0;
    *(undefined2 *)((int)puVar1 + 2) = 0;
    *(undefined2 *)puVar1 = 0;
    puVar1 = puVar1 + 7;
    iVar2 = iVar2 + -1;
  } while (-1 < iVar2);
  in_EAX[0xd0] = 0xf;
  in_EAX[0xcf] = 0;
  *(undefined1 *)(in_EAX + 0xcb) = 0;
  in_EAX[0xd1] = 0;
  in_EAX[0xd2] = 0;
  in_EAX[0xda] = 0xf;
  in_EAX[0xd9] = 0;
  *(undefined1 *)(in_EAX + 0xd5) = 0;
  in_EAX[0xdb] = 0;
  in_EAX[0xdc] = 0;
  return;
}

