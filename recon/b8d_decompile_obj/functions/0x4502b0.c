// rea decompile_all
// name: FUN_004502b0
// address: 0x4502b0
// body: available
// range: 0x4502b0-0x45035e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004502b0(void)

{
  ushort *puVar1;
  int iVar2;
  int in_ECX;
  uint uVar3;
  
  iVar2 = *(int *)(in_ECX + 0x1c8);
  if (iVar2 < *(int *)(in_ECX + 0x1c4)) {
    *(int *)(in_ECX + 0x1c8) = iVar2 + 10;
    return;
  }
  if ((((*(int *)(in_ECX + 0x1c0) < 1) && (499 < *(int *)(in_ECX + 0x1c4))) && (499 < iVar2)) &&
     (*(int **)(in_ECX + 4) != (int *)0x0)) {
    iVar2 = (**(code **)(**(int **)(in_ECX + 4) + 0x3c))();
    uVar3 = 0;
    if (*(int *)(iVar2 + 0x1d0) != 0) {
      do {
        if ((*(ushort *)(*(int *)(*(int *)(*(int *)(iVar2 + 0x1c8) + uVar3 * 4) + 0x2c) + 6) &
            0x8000) != 0) {
          FUN_0040ba50(*(undefined4 *)(in_ECX + 0x70));
        }
        puVar1 = (ushort *)(*(int *)(*(int *)(iVar2 + 0x1c8) + uVar3 * 4) + 0x30);
        *puVar1 = *puVar1 & 0xfffe;
        uVar3 = uVar3 + 1;
      } while (uVar3 < *(uint *)(iVar2 + 0x1d0));
    }
    FUN_004086f0("DESTROY_SURFACE",0x3f800000);
  }
  return;
}

