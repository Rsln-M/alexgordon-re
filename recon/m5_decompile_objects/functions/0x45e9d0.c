// rea decompile_all
// name: FUN_0045e9d0
// address: 0x45e9d0
// body: available
// range: 0x45e9d0-0x45eacc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e9d0(void)

{
  ushort *puVar1;
  int iVar2;
  int in_ECX;
  
  FUN_00408030();
  *(undefined4 *)(in_ECX + 0x1d8) = *(undefined4 *)(in_ECX + 0xc);
  puVar1 = (ushort *)(in_ECX + 0x1e4);
  *(undefined4 *)(in_ECX + 0x1dc) = *(undefined4 *)(in_ECX + 0x10);
  FUN_004012d0(&DAT_005fcf24);
  *(undefined4 *)(in_ECX + 0x214) = 0;
  *(undefined4 *)(in_ECX + 0x218) = 0;
  *(ushort **)(in_ECX + 0x200) = puVar1;
  if (puVar1 != (ushort *)0x0) {
    *(uint *)(in_ECX + 0x208) = (uint)*puVar1 << 10;
    iVar2 = (int)ROUND(*(float *)(in_ECX + 0x224) * (float)*(ushort *)(in_ECX + 0x1e6));
    if (iVar2 < 1) {
      *(undefined4 *)(in_ECX + 0x20c) = 0;
    }
    else {
      *(int *)(in_ECX + 0x20c) = *(int *)(in_ECX + 0x208) / iVar2;
    }
  }
  if (*(int *)(in_ECX + 0x200) != 0) {
    *(undefined1 *)(in_ECX + 0x210) = 4;
    *(undefined4 *)(in_ECX + 0x214) = 0;
    *(undefined4 *)(in_ECX + 0x218) = 0;
    if (*(char *)(*(int *)(in_ECX + 0x200) + 0x18) == '\0') {
      *(undefined4 *)(in_ECX + 0x204) = 0;
    }
    else {
      *(undefined1 *)(in_ECX + 0x210) = 6;
      *(int *)(in_ECX + 0x204) = *(int *)(in_ECX + 0x208) + -1;
    }
    *(byte *)(in_ECX + 0x210) = *(byte *)(in_ECX + 0x210) | 1;
  }
  *(undefined4 *)(in_ECX + 0x220) = 0;
  *(undefined4 *)(in_ECX + 0x21c) = 0;
  *(undefined4 *)(in_ECX + 0x228) = 0;
  *(undefined4 *)(in_ECX + 0x22c) = 0;
  return;
}

