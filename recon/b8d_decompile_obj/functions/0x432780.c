// rea decompile_all
// name: FUN_00432780
// address: 0x432780
// body: available
// range: 0x432780-0x432887 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


float10 FUN_00432780(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  float *unaff_EBX;
  int unaff_ESI;
  float *unaff_EDI;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 fVar8;
  float10 fVar9;
  
  iVar6 = thunk_FUN_004f00a0();
  fVar1 = *(float *)(unaff_ESI + 0x18);
  fVar2 = *(float *)(unaff_ESI + 0x14);
  fVar3 = *(float *)(unaff_ESI + 0x14);
  iVar7 = thunk_FUN_004f00a0();
  fVar4 = (*(float *)(unaff_ESI + 0x20) - *(float *)(unaff_ESI + 0x1c)) *
          (float)((float10)(iVar7 % 10000) / extraout_ST0) + *(float *)(unaff_ESI + 0x1c);
  iVar7 = thunk_FUN_004f00a0();
  fVar5 = (*(float *)(unaff_ESI + 0x28) - *(float *)(unaff_ESI + 0x24)) *
          (float)((float10)(iVar7 % 10000) / extraout_ST0_00) + *(float *)(unaff_ESI + 0x24);
  fVar8 = (float10)FUN_005def00();
  fVar9 = (float10)FUN_005dedd0();
  *unaff_EBX = *(float *)(unaff_ESI + 4) + fVar5 * (float)fVar8;
  unaff_EBX[1] = *(float *)(unaff_ESI + 8) + -(float)fVar9 * fVar5;
  *unaff_EDI = *unaff_EDI + fVar4 * (float)fVar8;
  unaff_EDI[1] = -(float)fVar9 * fVar4 + unaff_EDI[1];
  return (float10)((fVar1 - fVar2) * ((float)(iVar6 % 10000) / 10000.0) + fVar3);
}

