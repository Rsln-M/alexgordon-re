// rea decompile_all
// name: FUN_0045b780
// address: 0x45b780
// body: available
// range: 0x45b780-0x45b86d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045b780(void)

{
  int iVar1;
  int in_ECX;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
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
  iVar1 = (uint)*(byte *)(in_ECX + 0x244) * 0x104;
  *(int *)(in_ECX + 0x248) = iVar1 + 0x9c + *(int *)(*(int *)(in_ECX + 0x70) + 0x170);
  puVar3 = (undefined4 *)(iVar1 + 0x120 + *(int *)(*(int *)(in_ECX + 0x70) + 0x170));
  puVar4 = (undefined4 *)(in_ECX + 0x228);
  for (iVar2 = 7; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  FUN_0040e940(in_ECX);
  FUN_0040e840(in_ECX,1,1);
  *(undefined4 *)(in_ECX + 0x25c) = 0;
  if ((*(ushort *)(in_ECX + 0x30) & 8) != 0) {
    *(ushort *)(in_ECX + 0x7a) = *(ushort *)(in_ECX + 0x7a) | 0xf;
    *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) | 3;
    if (0 < *(int *)(*(int *)(in_ECX + 0x248) + 0xa0)) {
      *(short *)(in_ECX + 0x1e2) =
           (short)(((uint)*(ushort *)(*(int *)(in_ECX + 0x248) + 0xa0) * 100) / 1000);
      return;
    }
    *(undefined2 *)(in_ECX + 0x1e2) = 500;
  }
  return;
}

