// rea decompile_all
// name: FUN_004401e0
// address: 0x4401e0
// body: available
// range: 0x4401e0-0x440358 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004401e0(int *param_1)

{
  float fVar1;
  float *pfVar2;
  int in_ECX;
  float unaff_ESI;
  float10 fVar3;
  float fStack_30;
  float local_28;
  float fStack_24;
  float fStack_20;
  undefined1 auStack_1c [8];
  undefined1 auStack_14 [16];
  
  if ((param_1 != *(int **)(in_ECX + 0x278)) && (param_1 != *(int **)(in_ECX + 0x27c))) {
    (**(code **)(*param_1 + 0x60))(&local_28);
    (**(code **)(*param_1 + 0x68))(auStack_1c,auStack_14);
    if (((*(ushort *)(in_ECX + 0x274) & 0x200) == 0) ||
       (*(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) <= fStack_20 + fStack_30)) {
      pfVar2 = (float *)FUN_0041f9c0(0x40000000);
      fVar1 = (*pfVar2 + fStack_24 + unaff_ESI) -
              (*(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc) +
              *(float *)(in_ECX + 0x1c8) * 0.5);
      local_28 = (pfVar2[1] + fStack_20 + fStack_30) -
                 (*(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) +
                 *(float *)(in_ECX + 0x1cc) * 0.5);
      fVar3 = (float10)FUN_00403e30(fVar1 * fVar1 + local_28 * local_28);
      local_28 = *(float *)(in_ECX + 0x28c) * local_28;
      FUN_00404a40((float)fVar3);
      (**(code **)(*param_1 + 0x94))(0xbf800000);
      return;
    }
  }
  return;
}

