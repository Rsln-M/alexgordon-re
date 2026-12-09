// rea decompile_all
// name: FUN_00449570
// address: 0x449570
// body: available
// range: 0x449570-0x449676 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00449570(void)

{
  uint uVar1;
  int *piVar2;
  uint uVar3;
  int unaff_ESI;
  float unaff_EDI;
  float fStack_20;
  float local_1c;
  undefined1 auStack_18 [8];
  undefined1 auStack_10 [16];
  
  uVar3 = *(uint *)(unaff_ESI + 0x2a8);
  if ((0 < (int)uVar3) && (uVar3 < *(uint *)(unaff_ESI + 0x28c))) {
LAB_00449586:
    return CONCAT31((int3)(uVar3 >> 8),1);
  }
  if ((*(short *)(unaff_ESI + 0x290) != 0) || (*(short *)(unaff_ESI + 0x292) != 0)) {
    uVar3 = *(uint *)(unaff_ESI + 0x70);
    piVar2 = *(int **)(*(int *)(uVar3 + 0x170) + 0x5c);
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 0x60))();
      (**(code **)(*piVar2 + 0x68))(auStack_18,auStack_10);
      uVar1 = (uint)ROUND((fStack_20 + (float)&local_1c) -
                          (*(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc) +
                          *(float *)(unaff_ESI + 0x1c8) * 0.5));
      uVar3 = (int)uVar1 >> 0x1f;
      uVar3 = (uVar1 ^ uVar3) - uVar3;
      if ((int)uVar3 < (int)*(short *)(unaff_ESI + 0x290)) {
        uVar1 = (uint)ROUND((local_1c + unaff_EDI) -
                            (*(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10) +
                            *(float *)(unaff_ESI + 0x1cc) * 0.5));
        uVar3 = (int)uVar1 >> 0x1f;
        uVar3 = (uVar1 ^ uVar3) - uVar3;
        if ((int)uVar3 < (int)*(short *)(unaff_ESI + 0x292)) goto LAB_00449586;
      }
    }
  }
  return uVar3 & 0xffffff00;
}

