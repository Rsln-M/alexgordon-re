// rea decompile_all
// name: FUN_0041ded0
// address: 0x41ded0
// body: available
// range: 0x41ded0-0x41e001 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041ded0(void)

{
  ushort uVar1;
  float fVar2;
  int iVar3;
  int unaff_ESI;
  float10 fVar4;
  float *pfVar5;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  
  *(undefined4 *)(unaff_ESI + 0xf0c) = 0;
  *(undefined4 *)(unaff_ESI + 0xf10) = 0;
  *(undefined4 *)(unaff_ESI + 0xf08) = 0;
  uVar1 = *(ushort *)(*(int *)(unaff_ESI + 0xef4) + 0x1f0);
  if (((uVar1 & 1) == 0) && ((uVar1 & 2) != 0)) {
    pfVar5 = &fStack_14;
    iVar3 = (**(code **)(**(int **)(*(int *)(unaff_ESI + 0xef4) + 4) + 0x3c))();
    (**(code **)(*(int *)**(undefined4 **)(iVar3 + 0x1c8) + 0x70))(&fStack_14);
    fStack_c = *(float *)(unaff_ESI + 0x1c4) + *(float *)(unaff_ESI + 0x10) +
               *(float *)(unaff_ESI + 0xf1c);
    fStack_10 = *(float *)(unaff_ESI + 0xc) - (float)pfVar5;
    fVar4 = (float10)FUN_005deb8a(fStack_c - fStack_14);
    fVar2 = 1.5707964 - (float)fVar4;
    *(float *)(unaff_ESI + 0xf08) = fVar2;
    if (3.1415927 < fVar2) {
      *(float *)(unaff_ESI + 0xf08) = 3.1415927 - fVar2;
    }
    if ((ABS(*(float *)(unaff_ESI + 0xf08)) < 1.5707964) && (0.1 < *(float *)(unaff_ESI + 0xf14))) {
      *(float *)(unaff_ESI + 0xf0c) =
           (((*(float *)(unaff_ESI + 0x1d0) + *(float *)(unaff_ESI + 0x1d0)) /
            *(float *)(unaff_ESI + 0xf14)) * (1.0 - ABS(*(float *)(unaff_ESI + 0xf08)) / 1.5707964)
           * *(float *)(unaff_ESI + 0xf14)) / *(float *)(unaff_ESI + 0xf18) +
           *(float *)(unaff_ESI + 0xf0c);
      return;
    }
  }
  return;
}

