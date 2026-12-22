// rea decompile_all
// name: FUN_004411e0
// address: 0x4411e0
// body: available
// range: 0x4411e0-0x4412f2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_004411e0(void)

{
  float fVar1;
  float fVar2;
  int unaff_ESI;
  int *unaff_EDI;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float local_14;
  undefined1 auStack_10 [8];
  float fStack_8;
  float fStack_4;
  
  if (unaff_EDI != (int *)0x0) {
    (**(code **)(*unaff_EDI + 0x60))();
    (**(code **)(*unaff_EDI + 0x68))(&fStack_20,auStack_10);
    fStack_20 = (float)&local_14 + fStack_20;
    fVar1 = *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0xc);
    fVar2 = fVar1 - fStack_4;
    if ((NAN(fVar2) || NAN(fStack_20)) || fVar2 < fStack_20 == (fVar2 == fStack_20)) {
      fStack_18 = fStack_18 + fStack_20;
    }
    else {
      fStack_18 = fStack_4 + *(float *)(unaff_ESI + 0x1c8) + fVar1;
      fVar2 = fStack_20;
    }
    if (fVar2 < fStack_18) {
      fVar1 = fStack_1c + fStack_24;
      if (*(float *)(unaff_ESI + 0x10) <= fStack_1c) {
        fVar2 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10) +
                *(float *)(unaff_ESI + 0x1cc);
      }
      else {
        fVar1 = fVar1 + local_14;
        fVar2 = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10);
      }
      if (ABS(fVar1 - fVar2) <= fStack_8) {
        if (fVar1 - fVar2 <= 0.0) {
          return 0xffffffff;
        }
        return 1;
      }
    }
  }
  return 0;
}

