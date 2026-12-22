// rea decompile_all
// name: FUN_0043d950
// address: 0x43d950
// body: available
// range: 0x43d950-0x43da21 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0043d950(void)

{
  float fVar1;
  undefined2 extraout_var;
  uint uVar2;
  int unaff_ESI;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  undefined1 local_14 [4];
  undefined1 auStack_10 [16];
  
  uVar2 = *(uint *)(unaff_ESI + 0x70);
  if (*(int *)(*(int *)(uVar2 + 0x170) + 0x5c) != 0) {
    (**(code **)(**(int **)(*(int *)(uVar2 + 0x170) + 0x5c) + 0x60))();
    (**(code **)(**(int **)(*(int *)(*(int *)(unaff_ESI + 0x70) + 0x170) + 0x5c) + 0x68))
              (&fStack_20,auStack_10);
    fVar1 = *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
    fStack_20 = (float)local_14 + fStack_20;
    if ((NAN(fStack_20) || NAN(fVar1)) || fStack_20 < fVar1 == (fStack_20 == fVar1)) {
      fVar1 = *(float *)(unaff_ESI + 0x1c8) + fVar1;
      uVar2 = CONCAT22(extraout_var,
                       (ushort)(fVar1 < fStack_20) << 8 |
                       (ushort)(NAN(fVar1) || NAN(fStack_20)) << 10 |
                       (ushort)(fVar1 == fStack_20) << 0xe);
      if (fVar1 < fStack_20 || (fVar1 == fStack_20) != 0) goto LAB_0043d9d7;
    }
    else {
      fStack_20 = fStack_20 + fStack_18;
      uVar2 = CONCAT22(extraout_var,
                       (ushort)(fStack_20 < fVar1) << 8 |
                       (ushort)(NAN(fStack_20) || NAN(fVar1)) << 10 |
                       (ushort)(fStack_20 == fVar1) << 0xe);
      if (fStack_20 < fVar1 || (fStack_20 == fVar1) != 0) goto LAB_0043d9d7;
    }
    fVar1 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10) +
            *(float *)(unaff_ESI + 0x1cc);
    fStack_1c = fStack_24 + fStack_1c;
    uVar2 = CONCAT22((short)(uVar2 >> 0x10),
                     (ushort)(fStack_1c < fVar1) << 8 | (ushort)(NAN(fStack_1c) || NAN(fVar1)) << 10
                     | (ushort)(fStack_1c == fVar1) << 0xe);
    if (fStack_1c >= fVar1 && (fStack_1c == fVar1) == 0) {
      return CONCAT31((int3)(uVar2 >> 8),1);
    }
  }
LAB_0043d9d7:
  return uVar2 & 0xffffff00;
}

